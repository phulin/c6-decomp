#pragma once

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x214df70
    ~IndexList();
    // XP2 declaration 0x2156cc0
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void> &&);
    // XP2 declaration 0x214df00
    IndexList();
    // No separate body
    IndexList(const FixedPointT<8> &);
    // No separate body
    void Initialize(const FixedPointT<8> &);
    // XP2 declaration 0x21511c0
    void Reset();
    // XP2 declaration 0x214f6a0
    void Reset(const FixedPointT<8> & value);
    // XP2 declaration 0x2156c60
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x210fa30
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x214f140
    const FixedPointT<8> & operator[](int i) const;
    // No separate body
    FixedPointT<8> & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2151270
    std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2070af0
    IndexList(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    // XP2 declaration 0x2070c00
    ~IndexList();
    // XP2 declaration 0x2070c10
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    // XP2 declaration 0x2070a50
    IndexList();
    // No separate body
    IndexList(const FixedPointT<8> &);
    // No separate body
    void Initialize(const FixedPointT<8> &);
    // XP2 declaration 0x2070c90
    void Reset();
    // XP2 declaration 0x206c1a0
    void Reset(const FixedPointT<8> & value);
    // XP2 declaration 0x206ff20
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2070d40
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x206e0a0
    const FixedPointT<8> & operator[](int i) const;
    // XP2 declaration 0x206e0e0
    FixedPointT<8> & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2070d50
    std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x21d5a80
    ~IndexList();
    // No separate body
    IndexList();
    // XP2 declaration 0x21d57b0
    IndexList(const FixedPointT<8> & init);
    // No separate body
    void Initialize(const FixedPointT<8> &);
    // No separate body
    void Reset();
    // XP2 declaration 0x21d6ed0
    void Reset(const FixedPointT<8> & value);
    // No separate body
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const FixedPointT<8> & operator[](int) const;
    // XP2 declaration 0x21d5830
    FixedPointT<8> & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x21d58b0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x21d58c0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x1ff8400
    ~IndexList();
    // XP2 declaration 0x1ff8540
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> &&);
    // XP2 declaration 0x1ffadf0
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> &);
    // XP2 declaration 0x1ff75c0
    IndexList();
    // No separate body
    IndexList(const FixedPointT<8> &);
    // XP2 declaration 0x2127260
    void Initialize(const FixedPointT<8> & init);
    // XP2 declaration 0x1ff80c0
    void Reset();
    // XP2 declaration 0x1fe3c40
    void Reset(const FixedPointT<8> & value);
    // XP2 declaration 0x1ff84e0
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x1ff8170
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x20e0f90
    const FixedPointT<8> & operator[](int i) const;
    // XP2 declaration 0x2127bf0
    FixedPointT<8> & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x1ff8180
    std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2b75120
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    // XP2 declaration 0x2b78e60
    ~IndexList();
    // XP2 declaration 0x2b78ef0
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    // XP2 declaration 0x2b78350
    IndexList();
    // No separate body
    IndexList(const FixedPointT<8> &);
    // No separate body
    void Initialize(const FixedPointT<8> &);
    // XP2 declaration 0x2b74b30
    void Reset();
    // XP2 declaration 0x2b74010
    void Reset(const FixedPointT<8> & value);
    // XP2 declaration 0x2b78eb0
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2b78e50
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x20a1410
    const FixedPointT<8> & operator[](int i) const;
    // XP2 declaration 0x2b74920
    FixedPointT<8> & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // XP2 declaration 0x2b73dc0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x2b741f0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2b7b720
    std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>
namespace GameCore {
class IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x1ff7470
    ~IndexList();
    // XP2 declaration 0x1ff7590
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    // XP2 declaration 0x1ffac80
    GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    // XP2 declaration 0x271bcd0
    IndexList(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    // XP2 declaration 0x2b37580
    IndexList(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    // XP2 declaration 0x1ff6650
    IndexList();
    // XP2 declaration 0x2b98270
    IndexList(const FixedPointT<8> & init);
    // XP2 declaration 0x21272b0
    void Initialize(const FixedPointT<8> & init);
    // XP2 declaration 0x1ff7150
    void Reset();
    // XP2 declaration 0x1fe3cc0
    void Reset(const FixedPointT<8> & value);
    // XP2 declaration 0x1ff7550
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x1ff7200
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x20e1010
    const FixedPointT<8> & operator[](int i) const;
    // XP2 declaration 0x1fe5420
    FixedPointT<8> & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x1ff7210
    std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    FixedPointT<8> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b7670
    ~IndexList();
    // XP2 declaration 0x26b7660
    IndexList();
    // No separate body
    IndexList(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &));
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8980
    void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &));
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    GameCore::AI::BehaviorTree::ACTION_STATE (*const & operator[](int) const)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &);
    // XP2 declaration 0x26b8460
    GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::BehaviorTree::ACTION_STATE (* s_Purgatory)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b76b0
    ~IndexList();
    // XP2 declaration 0x26b76a0
    IndexList();
    // No separate body
    IndexList(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b89c0
    void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    GameCore::AI::BehaviorTree::ACTION_STATE (*const & operator[](int) const)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // XP2 declaration 0x26b84a0
    GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::BehaviorTree::ACTION_STATE (* s_Purgatory)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b76f0
    ~IndexList();
    // XP2 declaration 0x26b76e0
    IndexList();
    // No separate body
    IndexList(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8a80
    void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    GameCore::AI::BehaviorTree::ACTION_STATE (*const & operator[](int) const)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // XP2 declaration 0x26b8520
    GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::BehaviorTree::ACTION_STATE (* s_Purgatory)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b76d0
    ~IndexList();
    // XP2 declaration 0x26b76c0
    IndexList();
    // No separate body
    IndexList(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Initialize(GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8a40
    void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    // No separate body
    const Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    GameCore::AI::BehaviorTree::ACTION_STATE (*const & operator[](int) const)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // XP2 declaration 0x26b84e0
    GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::BehaviorTree::ACTION_STATE (* s_Purgatory)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> {
private:
    /* template argument T = GameCore::AI::DiplomaticPreference */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x206cd90
    ~IndexList();
    // No separate body
    IndexList();
    // XP2 declaration 0x206c860
    IndexList(const GameCore::AI::DiplomaticPreference & init);
    // XP2 declaration 0x206d3d0
    void Initialize(const GameCore::AI::DiplomaticPreference & init);
    // XP2 declaration 0x207f300
    void Reset(const GameCore::AI::DiplomaticPreference & value);
    // No separate body
    void Reset();
    // No separate body
    const Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x206e5e0
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x208f0d0
    const GameCore::AI::DiplomaticPreference & operator[](int i) const;
    // No separate body
    GameCore::AI::DiplomaticPreference & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::DiplomaticPreference s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> {
private:
    /* template argument T = GameCore::AI::GovernorAnalysis */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x211c3c0
    ~IndexList();
    // XP2 declaration 0x211c630
    GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> & operator=(GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> &&);
    // XP2 declaration 0x211b680
    IndexList();
    // No separate body
    IndexList(const GameCore::AI::GovernorAnalysis &);
    // No separate body
    void Initialize(const GameCore::AI::GovernorAnalysis &);
    // XP2 declaration 0x2119490
    void Reset();
    // No separate body
    void Reset(const GameCore::AI::GovernorAnalysis &);
    // XP2 declaration 0x211c4b0
    const Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2118fa0
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x21192b0
    const GameCore::AI::GovernorAnalysis & operator[](int i) const;
    // XP2 declaration 0x21194a0
    GameCore::AI::GovernorAnalysis & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x211dd80
    std::__1::enable_if_t<!std::is_arithmetic<GovernorAnalysis>::value && !std::is_same<GovernorAnalysis, FixedPoint>::value && std::is_class<GovernorAnalysis>::value, void> DoReset<GameCore::AI::GovernorAnalysis>();
    Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::GovernorAnalysis s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> {
private:
    /* template argument T = GameCore::AI::GovernorPromotionAnalysis */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x211a840
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & operator=(const GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> &);
    // XP2 declaration 0x211d650
    ~IndexList();
    // XP2 declaration 0x211d8b0
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & operator=(GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> &&);
    // XP2 declaration 0x211ca10
    IndexList();
    // No separate body
    IndexList(const GameCore::AI::GovernorPromotionAnalysis &);
    // No separate body
    void Initialize(const GameCore::AI::GovernorPromotionAnalysis &);
    // XP2 declaration 0x2118e00
    void Reset();
    // No separate body
    void Reset(const GameCore::AI::GovernorPromotionAnalysis &);
    // XP2 declaration 0x211d740
    const Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2118fe0
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2119320
    const GameCore::AI::GovernorPromotionAnalysis & operator[](int i) const;
    // XP2 declaration 0x21194e0
    GameCore::AI::GovernorPromotionAnalysis & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // XP2 declaration 0x2119390
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x21193a0
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x211a000
    std::__1::enable_if_t<!std::is_arithmetic<GovernorPromotionAnalysis>::value && !std::is_same<GovernorPromotionAnalysis, FixedPoint>::value && std::is_class<GovernorPromotionAnalysis>::value, void> DoReset<GameCore::AI::GovernorPromotionAnalysis>();
    Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::AI::GovernorPromotionAnalysis s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>
namespace GameCore {
class IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> {
private:
    /* template argument T = GameCore::Congress::Resolution */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2c50e40
    GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> & operator=(const GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> &);
    // XP2 declaration 0x2c54220
    ~IndexList();
    // XP2 declaration 0x2c54270
    GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> & operator=(GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> &&);
    // XP2 declaration 0x2c53750
    IndexList();
    // No separate body
    IndexList(const GameCore::Congress::Resolution &);
    // No separate body
    void Initialize(const GameCore::Congress::Resolution &);
    // XP2 declaration 0x2c4efe0
    void Reset();
    // No separate body
    void Reset(const GameCore::Congress::Resolution &);
    // XP2 declaration 0x2c50170
    const Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2c51010
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2c4fe40
    const GameCore::Congress::Resolution & operator[](int i) const;
    // XP2 declaration 0x2c4f180
    GameCore::Congress::Resolution & operator[](int i);
    // XP2 declaration 0x2c4fe20
    bool IsValidIndex(uint uiIndex) const;
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2c543c0
    std::__1::enable_if_t<!std::is_arithmetic<Resolution>::value && !std::is_same<Resolution, FixedPoint>::value && std::is_class<Resolution>::value, void> DoReset<GameCore::Congress::Resolution>();
    Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::Congress::Resolution s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void>
namespace GameCore {
class IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> {
private:
    /* template argument T = GameCore::ImprovementTypes */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2b43e70
    ~IndexList();
    // XP2 declaration 0x2b43fa0
    GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> & operator=(GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> &&);
    // XP2 declaration 0x2b51030
    GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> & operator=(const GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> &);
    // XP2 declaration 0x2b432b0
    IndexList();
    // No separate body
    IndexList(const GameCore::ImprovementTypes &);
    // XP2 declaration 0x2b34e20
    void Initialize(const GameCore::ImprovementTypes & init);
    // XP2 declaration 0x2b351a0
    void Reset(const GameCore::ImprovementTypes & value);
    // XP2 declaration 0x2b43da0
    void Reset();
    // XP2 declaration 0x2b43f50
    const Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2b43e50
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x263e1c0
    const GameCore::ImprovementTypes & operator[](int i) const;
    // XP2 declaration 0x243b0a0
    GameCore::ImprovementTypes & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    GameCore::ImprovementTypes s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>
namespace GameCore {
class IndexList<Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> {
private:
    /* template argument T = Types::StaticArray<bool, 64> */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2ab4f30
    ~IndexList();
    // XP2 declaration 0x2ab4ed0
    IndexList();
    // No separate body
    IndexList(const Types::StaticArray<bool, 64> &);
    // No separate body
    void Initialize(const Types::StaticArray<bool, 64> &);
    // XP2 declaration 0x2abe560
    void Reset();
    // No separate body
    void Reset(const Types::StaticArray<bool, 64> &);
    // No separate body
    const Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2abe610
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const Types::StaticArray<bool, 64> & operator[](int) const;
    // No separate body
    Types::StaticArray<bool, 64> & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2abe630
    std::__1::enable_if_t<!std::is_arithmetic<StaticArray<bool, 64> >::value && !std::is_same<StaticArray<bool, 64>, FixedPoint>::value && std::is_class<StaticArray<bool, 64> >::value, void> DoReset<Types::StaticArray<bool, 64> >();
    Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    Types::StaticArray<bool, 64> s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x294d3e0
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &);
    // XP2 declaration 0x29507d0
    ~IndexList();
    // XP2 declaration 0x29509f0
    IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &&);
    // XP2 declaration 0x294d140
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x294d460
    void Reset();
    // XP2 declaration 0x294d1a0
    void Reset(const bool & value);
    // XP2 declaration 0x294d2e0
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x294d210
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const bool & operator[](int) const;
    // No separate body
    bool & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x294d470
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2070f30
    IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    // XP2 declaration 0x2070fd0
    ~IndexList();
    // XP2 declaration 0x2070fe0
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    // XP2 declaration 0x2070ea0
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x2071060
    void Reset();
    // XP2 declaration 0x206c300
    void Reset(const bool & value);
    // XP2 declaration 0x206ffd0
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2071110
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x206e140
    const bool & operator[](int i) const;
    // XP2 declaration 0x206e180
    bool & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2071130
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2ad60a0
    ~IndexList();
    // XP2 declaration 0x2ad63d0
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> &&);
    // XP2 declaration 0x2ad6090
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x2abe9b0
    void Reset();
    // XP2 declaration 0x2ab6b50
    void Reset(const bool & value);
    // XP2 declaration 0x2ad6210
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2abea60
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const bool & operator[](int) const;
    // No separate body
    bool & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2abea70
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x21ac4d0
    ~IndexList();
    // XP2 declaration 0x21ac130
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x21ad360
    void Reset();
    // XP2 declaration 0x21abf70
    void Reset(const bool & value);
    // XP2 declaration 0x21ad1f0
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x21ad410
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const bool & operator[](int) const;
    // XP2 declaration 0x21ac950
    bool & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x21ad420
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x218fe00
    ~IndexList();
    // XP2 declaration 0x218ff20
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void> &&);
    // XP2 declaration 0x218f270
    IndexList();
    // No separate body
    IndexList(const bool &);
    // XP2 declaration 0x218a110
    void Initialize(const bool & init);
    // XP2 declaration 0x218a300
    void Reset();
    // XP2 declaration 0x2191190
    void Reset(const bool & value);
    // XP2 declaration 0x218fee0
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x210cea0
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2189cc0
    const bool & operator[](int i) const;
    // XP2 declaration 0x218a020
    bool & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2191a10
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2a55a50
    ~IndexList();
    // XP2 declaration 0x2a55a40
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x2a55db0
    void Reset();
    // XP2 declaration 0x2a55b20
    void Reset(const bool & value);
    // XP2 declaration 0x2a55c20
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2a55e60
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const bool & operator[](int) const;
    // XP2 declaration 0x2a55c30
    bool & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2a55e70
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>
namespace GameCore {
class IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> {
private:
    /* template argument T = bool */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x294d150
    ~IndexList();
    // XP2 declaration 0x29509d0
    IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> &&);
    // XP2 declaration 0x294d130
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x294d0a0
    void Reset();
    // XP2 declaration 0x294d160
    void Reset(const bool & value);
    // XP2 declaration 0x294d300
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x294d200
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const bool & operator[](int) const;
    // No separate body
    bool & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x294d3a0
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    bool s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b7750
    ~IndexList();
    // XP2 declaration 0x26b7740
    IndexList();
    // No separate body
    IndexList(const char *(*const &)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &));
    // No separate body
    void Initialize(const char *(*const &)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8b40
    void Reset(const char *(*const & value)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &));
    // No separate body
    const Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const char *(*const & operator[](int) const)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    // XP2 declaration 0x26b8610
    const char *(*& operator[](int i))(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    const char *(* s_Purgatory)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x29fbd10
    ~IndexList();
    // XP2 declaration 0x29fba60
    IndexList();
    // XP2 declaration 0x29fbc00
    IndexList(const int & init);
    // XP2 declaration 0x29fba70
    void Initialize(const int & init);
    // No separate body
    void Reset();
    // XP2 declaration 0x29ff520
    void Reset(const int & value);
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x29fba80
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2a1c6c0
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &);
    // XP2 declaration 0x2a1df80
    ~IndexList();
    // XP2 declaration 0x2a1e010
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &&);
    // XP2 declaration 0x2a1d430
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2a1df20
    void Reset();
    // XP2 declaration 0x2a1c560
    void Reset(const int & value);
    // XP2 declaration 0x2a1dfd0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2a1df30
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x28bcfd0
    const int & operator[](int i) const;
    // XP2 declaration 0x2a1c600
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2a1df40
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2070430
    IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    // XP2 declaration 0x20704d0
    ~IndexList();
    // XP2 declaration 0x20704e0
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    // XP2 declaration 0x20703a0
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2070560
    void Reset();
    // XP2 declaration 0x206bec0
    void Reset(const int & value);
    // XP2 declaration 0x206fe70
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2070610
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x206e040
    const int & operator[](int i) const;
    // XP2 declaration 0x206c010
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2070620
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x20a1050
    ~IndexList();
    // No separate body
    IndexList();
    // XP2 declaration 0x20a0fb0
    IndexList(const int & init);
    // No separate body
    void Initialize(const int &);
    // No separate body
    void Reset();
    // XP2 declaration 0x20a2ee0
    void Reset(const int & value);
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x20a1010
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x20a0f20
    ~IndexList();
    // XP2 declaration 0x20a0e70
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // No separate body
    void Reset();
    // XP2 declaration 0x20a0e80
    void Reset(const int & value);
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x20a0ec0
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x20a0f00
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x20a0f10
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x20a0dd0
    ~IndexList();
    // No separate body
    IndexList();
    // XP2 declaration 0x20a0d00
    IndexList(const int & init);
    // No separate body
    void Initialize(const int &);
    // No separate body
    void Reset();
    // XP2 declaration 0x20a2cc0
    void Reset(const int & value);
    // XP2 declaration 0x20a2d20
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x20a0d70
    int & operator[](int i);
    // XP2 declaration 0x20a0d50
    bool IsValidIndex(uint uiIndex) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x20a0db0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x20a0dc0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2c4ea40
    ~IndexList();
    // XP2 declaration 0x2c4e9e0
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2c50190
    void Reset();
    // No separate body
    void Reset(const int &);
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2c50240
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // No separate body
    int & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2c50250
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2b4a820
    ~IndexList();
    // XP2 declaration 0x2b4a940
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> &&);
    // XP2 declaration 0x2b50be0
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> &);
    // XP2 declaration 0x2b49c80
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2b35260
    void Reset();
    // XP2 declaration 0x2b34d20
    void Reset(const int & value);
    // XP2 declaration 0x2b4a900
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2b4a810
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2b356c0
    const int & operator[](int i) const;
    // XP2 declaration 0x2b35680
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2b4e0d0
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x20029a0
    ~IndexList();
    // XP2 declaration 0x2006e60
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    // XP2 declaration 0x2007c60
    IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    // XP2 declaration 0x2008450
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    // XP2 declaration 0x216fa90
    IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    // XP2 declaration 0x20028d0
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2006fa0
    void Reset();
    // XP2 declaration 0x2002960
    void Reset(const int & value);
    // XP2 declaration 0x2007150
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2002bf0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x21d66e0
    const int & operator[](int i) const;
    // No separate body
    int & operator[](int);
    // No separate body
    bool IsValidIndex(uint) const;
    // XP2 declaration 0x2002de0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x2002df0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2006fb0
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2129a50
    ~IndexList();
    // XP2 declaration 0x212cfe0
    IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &&);
    // XP2 declaration 0x2134180
    IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &);
    // XP2 declaration 0x2195050
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &&);
    // XP2 declaration 0x2129a40
    IndexList();
    // XP2 declaration 0x21949e0
    IndexList(const int & init);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x21950d0
    void Reset();
    // XP2 declaration 0x2194a60
    void Reset(const int & value);
    // XP2 declaration 0x2194aa0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2195180
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2194ab0
    const int & operator[](int i) const;
    // XP2 declaration 0x212a140
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2195190
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x2003c70
    ~IndexList();
    // XP2 declaration 0x2008d60
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> &);
    // XP2 declaration 0x2003b40
    IndexList();
    // No separate body
    IndexList(const int &);
    // No separate body
    void Initialize(const int &);
    // XP2 declaration 0x2008de0
    void Reset();
    // XP2 declaration 0x2003e20
    void Reset(const int & value);
    // XP2 declaration 0x20096b0
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2008e90
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x20bd120
    const int & operator[](int i) const;
    // XP2 declaration 0x2004230
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2008ea0
    std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>
namespace GameCore {
class IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void> {
private:
    /* template argument T = int */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x20a1190
    ~IndexList();
    // No separate body
    IndexList();
    // XP2 declaration 0x20a10d0
    IndexList(const int & init);
    // No separate body
    void Initialize(const int &);
    // No separate body
    void Reset();
    // XP2 declaration 0x20a2f20
    void Reset(const int & value);
    // No separate body
    const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    const int & operator[](int) const;
    // XP2 declaration 0x20a1120
    int & operator[](int i);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x20a1170
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // XP2 declaration 0x20a1180
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    int s_Purgatory;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b7690
    ~IndexList();
    // XP2 declaration 0x26b7680
    IndexList();
    // No separate body
    IndexList(unsigned int (*const &)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &));
    // No separate body
    void Initialize(unsigned int (*const &)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8a00
    void Reset(unsigned int (*const & value)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &));
    // No separate body
    const Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    unsigned int (*const & operator[](int) const)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &);
    // XP2 declaration 0x26b85a0
    unsigned int (*& operator[](int i))(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    unsigned int (* s_Purgatory)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b7730
    ~IndexList();
    // XP2 declaration 0x26b7720
    IndexList();
    // No separate body
    IndexList(unsigned int (*const &)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &));
    // No separate body
    void Initialize(unsigned int (*const &)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8b00
    void Reset(unsigned int (*const & value)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &));
    // XP2 declaration 0x26b8b80
    const Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    unsigned int (*const & operator[](int) const)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &);
    // XP2 declaration 0x26b8560
    unsigned int (*& operator[](int i))(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    unsigned int (* s_Purgatory)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &);  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>
namespace GameCore {
class IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> {
private:
    /* template argument T = void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &) */
    /* template argument COLLECTION = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> */
    /* template argument CALLFUNC = const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition> &(*)() */
    /* template argument Enable = void */
public:
    // XP2 declaration 0x26b7710
    ~IndexList();
    // XP2 declaration 0x26b7700
    IndexList();
    // No separate body
    IndexList(void (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &));
    // No separate body
    void Initialize(void (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &));
    // No separate body
    void Reset();
    // XP2 declaration 0x26b8ac0
    void Reset(void (*const & value)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &));
    // No separate body
    const Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> > & get() const;
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> > & edit();
    // No separate body
    void (*const & operator[](int) const)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &);
    // XP2 declaration 0x26b83c0
    void (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &);
    // No separate body
    bool IsValidIndex(uint) const;
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> > m_data;  // offset 0x0
    void (* s_Purgatory)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &);  // offset 0x18
};
}
#endif // XP2 scaffold
