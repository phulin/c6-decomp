#pragma once

#include "xp2/types.hpp"
#include "GameCore/index_list.hpp"

namespace GameCore {

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">> {
public:
    // XP2 declaration 0x210fa30
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x214df00
    IndexList();
    // XP2 declaration 0x214df70
    ~IndexList();
    // XP2 declaration 0x214f140
    // DWARF: const FixedPointT<8> & operator[](int i) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int i) const;
    // XP2 declaration 0x214f6a0
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
    // XP2 declaration 0x21511c0
    void Reset();
private:
    // XP2 declaration 0x2151270
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"FixedPointT<8>">);
public:
    // XP2 declaration 0x2156c60
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2156cc0
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void> &&);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">> & operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> {
public:
    // XP2 declaration 0x206c1a0
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
    // XP2 declaration 0x206e0a0
    // DWARF: const FixedPointT<8> & operator[](int i) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int i) const;
    // XP2 declaration 0x206e0e0
    // DWARF: FixedPointT<8> & operator[](int i);
    xp2::Type<"FixedPointT<8>"> & operator[](int i);
    // XP2 declaration 0x206ff20
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2070a50
    IndexList();
    // XP2 declaration 0x2070af0
    // DWARF: IndexList(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&);
    // XP2 declaration 0x2070c00
    ~IndexList();
    // XP2 declaration 0x2070c10
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &);
    // XP2 declaration 0x2070c90
    void Reset();
    // XP2 declaration 0x2070d40
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2070d50
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"FixedPointT<8>">);
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">> {
public:
    // XP2 declaration 0x21d57b0
    // DWARF: IndexList(const FixedPointT<8> & init);
    IndexList(const xp2::Type<"FixedPointT<8>"> & init);
    // XP2 declaration 0x21d5830
    // DWARF: FixedPointT<8> & operator[](int i);
    xp2::Type<"FixedPointT<8>"> & operator[](int i);
    // XP2 declaration 0x21d58b0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x21d58c0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator end();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> end();
    // XP2 declaration 0x21d5a80
    ~IndexList();
    // XP2 declaration 0x21d6ed0
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
private:
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> {
public:
    // XP2 declaration 0x1fe3c40
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
    // XP2 declaration 0x1ff75c0
    IndexList();
    // XP2 declaration 0x1ff80c0
    void Reset();
    // XP2 declaration 0x1ff8170
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x1ff8180
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"FixedPointT<8>">);
public:
    // XP2 declaration 0x1ff8400
    ~IndexList();
    // XP2 declaration 0x1ff84e0
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x1ff8540
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> &&);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> & operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> &&);
    // XP2 declaration 0x1ffadf0
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void> &);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> & operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> &);
    // XP2 declaration 0x20e0f90
    // DWARF: const FixedPointT<8> & operator[](int i) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int i) const;
    // XP2 declaration 0x2127260
    // DWARF: void Initialize(const FixedPointT<8> & init);
    void Initialize(const xp2::Type<"FixedPointT<8>"> & init);
    // XP2 declaration 0x2127bf0
    // DWARF: FixedPointT<8> & operator[](int i);
    xp2::Type<"FixedPointT<8>"> & operator[](int i);
private:
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> {
public:
    // XP2 declaration 0x20a1410
    // DWARF: const FixedPointT<8> & operator[](int i) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int i) const;
    // XP2 declaration 0x2b73dc0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator"> begin() const;
    // XP2 declaration 0x2b74010
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
    // XP2 declaration 0x2b741f0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x2b74920
    // DWARF: FixedPointT<8> & operator[](int i);
    xp2::Type<"FixedPointT<8>"> & operator[](int i);
    // XP2 declaration 0x2b74b30
    void Reset();
    // XP2 declaration 0x2b75120
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &);
    // XP2 declaration 0x2b78350
    IndexList();
    // XP2 declaration 0x2b78e50
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2b78e60
    ~IndexList();
    // XP2 declaration 0x2b78eb0
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2b78ef0
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&);
private:
    // XP2 declaration 0x2b7b720
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"FixedPointT<8>">);
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> {
public:
    // XP2 declaration 0x1fe3cc0
    // DWARF: void Reset(const FixedPointT<8> & value);
    void Reset(const xp2::Type<"FixedPointT<8>"> & value);
    // XP2 declaration 0x1fe5420
    // DWARF: FixedPointT<8> & operator[](int i);
    xp2::Type<"FixedPointT<8>"> & operator[](int i);
    // XP2 declaration 0x1ff6650
    IndexList();
    // XP2 declaration 0x1ff7150
    void Reset();
    // XP2 declaration 0x1ff7200
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x1ff7210
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void> DoReset<FixedPointT<8> >();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"FixedPointT<8>">);
public:
    // XP2 declaration 0x1ff7470
    ~IndexList();
    // XP2 declaration 0x1ff7550
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x1ff7590
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&);
    // XP2 declaration 0x1ffac80
    // DWARF: GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &);
    // XP2 declaration 0x20e1010
    // DWARF: const FixedPointT<8> & operator[](int i) const;
    const xp2::Type<"FixedPointT<8>"> & operator[](int i) const;
    // XP2 declaration 0x21272b0
    // DWARF: void Initialize(const FixedPointT<8> & init);
    void Initialize(const xp2::Type<"FixedPointT<8>"> & init);
    // XP2 declaration 0x271bcd0
    // DWARF: IndexList(const GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    IndexList(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &);
    // XP2 declaration 0x2b37580
    // DWARF: IndexList(GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&);
    // XP2 declaration 0x2b98270
    // DWARF: IndexList(const FixedPointT<8> & init);
    IndexList(const xp2::Type<"FixedPointT<8>"> & init);
private:
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"FixedPointT<8>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b7660
    IndexList();
    // XP2 declaration 0x26b7670
    ~IndexList();
    // XP2 declaration 0x26b8460
    // DWARF: GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &);
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &)"> operator[](int i);
    // XP2 declaration 0x26b8980
    // DWARF: void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &));
    void Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &)"> value);
private:
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b76a0
    IndexList();
    // XP2 declaration 0x26b76b0
    ~IndexList();
    // XP2 declaration 0x26b84a0
    // DWARF: GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> operator[](int i);
    // XP2 declaration 0x26b89c0
    // DWARF: void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    void Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value);
private:
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b76e0
    IndexList();
    // XP2 declaration 0x26b76f0
    ~IndexList();
    // XP2 declaration 0x26b8520
    // DWARF: GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> operator[](int i);
    // XP2 declaration 0x26b8a80
    // DWARF: void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    void Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value);
private:
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b76c0
    IndexList();
    // XP2 declaration 0x26b76d0
    ~IndexList();
    // XP2 declaration 0x26b84e0
    // DWARF: GameCore::AI::BehaviorTree::ACTION_STATE (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &);
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> operator[](int i);
    // XP2 declaration 0x26b8a40
    // DWARF: void Reset(GameCore::AI::BehaviorTree::ACTION_STATE (*const & value)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &));
    void Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value);
private:
    xp2::Type<"Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">> {
public:
    // XP2 declaration 0x206c860
    IndexList(const GameCore::AI::DiplomaticPreference & init);
    // XP2 declaration 0x206cd90
    ~IndexList();
    // XP2 declaration 0x206d3d0
    void Initialize(const GameCore::AI::DiplomaticPreference & init);
    // XP2 declaration 0x206e5e0
    // DWARF: Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x207f300
    void Reset(const GameCore::AI::DiplomaticPreference & value);
    // XP2 declaration 0x208f0d0
    const GameCore::AI::DiplomaticPreference & operator[](int i) const;
private:
    xp2::Type<"Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    GameCore::AI::DiplomaticPreference s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">> {
public:
    // XP2 declaration 0x2118fa0
    // DWARF: Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x21192b0
    const GameCore::AI::GovernorAnalysis & operator[](int i) const;
    // XP2 declaration 0x2119490
    void Reset();
    // XP2 declaration 0x21194a0
    GameCore::AI::GovernorAnalysis & operator[](int i);
    // XP2 declaration 0x211b680
    IndexList();
    // XP2 declaration 0x211c3c0
    ~IndexList();
    // XP2 declaration 0x211c4b0
    // DWARF: const Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x211c630
    // DWARF: GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> & operator=(GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> &&);
    IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">> & operator=(IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">> &&);
private:
    // XP2 declaration 0x211dd80
    // DWARF: std::__1::enable_if_t<!std::is_arithmetic<GovernorAnalysis>::value && !std::is_same<GovernorAnalysis, FixedPoint>::value && std::is_class<GovernorAnalysis>::value, void> DoReset<GameCore::AI::GovernorAnalysis>();
    xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<GovernorAnalysis>::value && !std::is_same<GovernorAnalysis, FixedPoint>::value && std::is_class<GovernorAnalysis>::value, void>"> DoReset(xp2::Specialization<"GameCore::AI::GovernorAnalysis">);
    xp2::Type<"Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::GovernorAnalysis"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> {
public:
    // XP2 declaration 0x2118e00
    void Reset();
    // XP2 declaration 0x2118fe0
    // DWARF: Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2119320
    const GameCore::AI::GovernorPromotionAnalysis & operator[](int i) const;
    // XP2 declaration 0x2119390
    // DWARF: Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator"> begin() const;
    // XP2 declaration 0x21193a0
    // DWARF: Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator"> end() const;
    // XP2 declaration 0x21194e0
    GameCore::AI::GovernorPromotionAnalysis & operator[](int i);
private:
    // XP2 declaration 0x211a000
    // DWARF: std::__1::enable_if_t<!std::is_arithmetic<GovernorPromotionAnalysis>::value && !std::is_same<GovernorPromotionAnalysis, FixedPoint>::value && std::is_class<GovernorPromotionAnalysis>::value, void> DoReset<GameCore::AI::GovernorPromotionAnalysis>();
    xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<GovernorPromotionAnalysis>::value && !std::is_same<GovernorPromotionAnalysis, FixedPoint>::value && std::is_class<GovernorPromotionAnalysis>::value, void>"> DoReset(xp2::Specialization<"GameCore::AI::GovernorPromotionAnalysis">);
public:
    // XP2 declaration 0x211a840
    // DWARF: GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & operator=(const GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> &);
    IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> & operator=(const IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> &);
    // XP2 declaration 0x211ca10
    IndexList();
    // XP2 declaration 0x211d650
    ~IndexList();
    // XP2 declaration 0x211d740
    // DWARF: const Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x211d8b0
    // DWARF: GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & operator=(GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> &&);
    IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> & operator=(IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::AI::GovernorPromotionAnalysis"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> {
public:
    // XP2 declaration 0x2c4efe0
    void Reset();
    // XP2 declaration 0x2c4f180
    GameCore::Congress::Resolution & operator[](int i);
    // XP2 declaration 0x2c4fe20
    bool IsValidIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2c4fe40
    const GameCore::Congress::Resolution & operator[](int i) const;
    // XP2 declaration 0x2c50170
    // DWARF: const Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2c50e40
    // DWARF: GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> & operator=(const GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> &);
    IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> & operator=(const IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> &);
    // XP2 declaration 0x2c51010
    // DWARF: Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2c53750
    IndexList();
    // XP2 declaration 0x2c54220
    ~IndexList();
    // XP2 declaration 0x2c54270
    // DWARF: GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> & operator=(GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void> &&);
    IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> & operator=(IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> &&);
private:
    // XP2 declaration 0x2c543c0
    // DWARF: std::__1::enable_if_t<!std::is_arithmetic<Resolution>::value && !std::is_same<Resolution, FixedPoint>::value && std::is_class<Resolution>::value, void> DoReset<GameCore::Congress::Resolution>();
    xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<Resolution>::value && !std::is_same<Resolution, FixedPoint>::value && std::is_class<Resolution>::value, void>"> DoReset(xp2::Specialization<"GameCore::Congress::Resolution">);
    xp2::Type<"Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"GameCore::Congress::Resolution"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> {
public:
    // XP2 declaration 0x243b0a0
    GameCore::ImprovementTypes & operator[](int i);
    // XP2 declaration 0x263e1c0
    const GameCore::ImprovementTypes & operator[](int i) const;
    // XP2 declaration 0x2b34e20
    void Initialize(const GameCore::ImprovementTypes & init);
    // XP2 declaration 0x2b351a0
    void Reset(const GameCore::ImprovementTypes & value);
    // XP2 declaration 0x2b432b0
    IndexList();
    // XP2 declaration 0x2b43da0
    void Reset();
    // XP2 declaration 0x2b43e50
    // DWARF: Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2b43e70
    ~IndexList();
    // XP2 declaration 0x2b43f50
    // DWARF: const Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2b43fa0
    // DWARF: GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> & operator=(GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> &&);
    IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> & operator=(IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> &&);
    // XP2 declaration 0x2b51030
    // DWARF: GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> & operator=(const GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void> &);
    IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> & operator=(const IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> &);
private:
    xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    GameCore::ImprovementTypes s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> {
public:
    // XP2 declaration 0x2ab4ed0
    IndexList();
    // XP2 declaration 0x2ab4f30
    ~IndexList();
    // XP2 declaration 0x2abe560
    void Reset();
    // XP2 declaration 0x2abe610
    // DWARF: Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2abe630
    // DWARF: std::__1::enable_if_t<!std::is_arithmetic<StaticArray<bool, 64> >::value && !std::is_same<StaticArray<bool, 64>, FixedPoint>::value && std::is_class<StaticArray<bool, 64> >::value, void> DoReset<Types::StaticArray<bool, 64> >();
    xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<StaticArray<bool, 64> >::value && !std::is_same<StaticArray<bool, 64>, FixedPoint>::value && std::is_class<StaticArray<bool, 64> >::value, void>"> DoReset(xp2::Specialization<"Types::StaticArray<bool, 64>">);
    xp2::Type<"Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"Types::StaticArray<bool, 64>"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> {
public:
    // XP2 declaration 0x294d140
    IndexList();
    // XP2 declaration 0x294d1a0
    void Reset(const bool & value);
    // XP2 declaration 0x294d210
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x294d2e0
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x294d3e0
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &);
    // XP2 declaration 0x294d460
    void Reset();
private:
    // XP2 declaration 0x294d470
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
public:
    // XP2 declaration 0x29507d0
    ~IndexList();
    // XP2 declaration 0x29509f0
    // DWARF: IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> {
public:
    // XP2 declaration 0x206c300
    void Reset(const bool & value);
    // XP2 declaration 0x206e140
    const bool & operator[](int i) const;
    // XP2 declaration 0x206e180
    bool & operator[](int i);
    // XP2 declaration 0x206ffd0
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2070ea0
    IndexList();
    // XP2 declaration 0x2070f30
    // DWARF: IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&);
    // XP2 declaration 0x2070fd0
    ~IndexList();
    // XP2 declaration 0x2070fe0
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &);
    // XP2 declaration 0x2071060
    void Reset();
    // XP2 declaration 0x2071110
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2071130
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> {
public:
    // XP2 declaration 0x2ab6b50
    void Reset(const bool & value);
    // XP2 declaration 0x2abe9b0
    void Reset();
    // XP2 declaration 0x2abea60
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2abea70
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
public:
    // XP2 declaration 0x2ad6090
    IndexList();
    // XP2 declaration 0x2ad60a0
    ~IndexList();
    // XP2 declaration 0x2ad6210
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2ad63d0
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void> &&);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> & operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">> {
public:
    // XP2 declaration 0x21abf70
    void Reset(const bool & value);
    // XP2 declaration 0x21ac130
    IndexList();
    // XP2 declaration 0x21ac4d0
    ~IndexList();
    // XP2 declaration 0x21ac950
    bool & operator[](int i);
    // XP2 declaration 0x21ad1f0
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x21ad360
    void Reset();
    // XP2 declaration 0x21ad410
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x21ad420
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">> {
public:
    // XP2 declaration 0x210cea0
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2189cc0
    const bool & operator[](int i) const;
    // XP2 declaration 0x218a020
    bool & operator[](int i);
    // XP2 declaration 0x218a110
    void Initialize(const bool & init);
    // XP2 declaration 0x218a300
    void Reset();
    // XP2 declaration 0x218f270
    IndexList();
    // XP2 declaration 0x218fe00
    ~IndexList();
    // XP2 declaration 0x218fee0
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x218ff20
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void> &&);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">> & operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">> &&);
    // XP2 declaration 0x2191190
    void Reset(const bool & value);
private:
    // XP2 declaration 0x2191a10
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">> {
public:
    // XP2 declaration 0x2a55a40
    IndexList();
    // XP2 declaration 0x2a55a50
    ~IndexList();
    // XP2 declaration 0x2a55b20
    void Reset(const bool & value);
    // XP2 declaration 0x2a55c20
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2a55c30
    bool & operator[](int i);
    // XP2 declaration 0x2a55db0
    void Reset();
    // XP2 declaration 0x2a55e60
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2a55e70
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> {
public:
    // XP2 declaration 0x294d0a0
    void Reset();
    // XP2 declaration 0x294d130
    IndexList();
    // XP2 declaration 0x294d150
    ~IndexList();
    // XP2 declaration 0x294d160
    void Reset(const bool & value);
    // XP2 declaration 0x294d200
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x294d300
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
private:
    // XP2 declaration 0x294d3a0
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
public:
    // XP2 declaration 0x29509d0
    // DWARF: IndexList(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> {
public:
    // XP2 declaration 0x2c2c1c0
    void Reset(const bool & value);
    // XP2 declaration 0x2c2c280
    bool & operator[](int i);
    // XP2 declaration 0x2c2c740
    const bool & operator[](int i) const;
    // XP2 declaration 0x2c2d520
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> & operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> &);
    // XP2 declaration 0x2c3f020
    IndexList();
    // XP2 declaration 0x2c3fb10
    void Reset();
    // XP2 declaration 0x2c3fbc0
    // DWARF: Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2c3fbd0
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"bool">);
public:
    // XP2 declaration 0x2c3fc10
    ~IndexList();
    // XP2 declaration 0x2c3fcf0
    // DWARF: const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2c3fd30
    // DWARF: GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &&);
    IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> & operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    bool s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b7740
    IndexList();
    // XP2 declaration 0x26b7750
    ~IndexList();
    // XP2 declaration 0x26b8610
    // DWARF: const char *(*& operator[](int i))(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &);
    const xp2::Type<"char *(*&)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &)"> operator[](int i);
    // XP2 declaration 0x26b8b40
    // DWARF: void Reset(const char *(*const & value)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &));
    void Reset(const xp2::Type<"char *(*const &)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &)"> value);
private:
    xp2::Type<"Types::Vector<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">> {
public:
    // XP2 declaration 0x29fba60
    IndexList();
    // XP2 declaration 0x29fba70
    void Initialize(const int & init);
    // XP2 declaration 0x29fba80
    int & operator[](int i);
    // XP2 declaration 0x29fbc00
    IndexList(const int & init);
    // XP2 declaration 0x29fbd10
    ~IndexList();
    // XP2 declaration 0x29ff520
    void Reset(const int & value);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> {
public:
    // XP2 declaration 0x28bcfd0
    const int & operator[](int i) const;
    // XP2 declaration 0x2a1c560
    void Reset(const int & value);
    // XP2 declaration 0x2a1c600
    int & operator[](int i);
    // XP2 declaration 0x2a1c6c0
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &);
    // XP2 declaration 0x2a1d430
    IndexList();
    // XP2 declaration 0x2a1df20
    void Reset();
    // XP2 declaration 0x2a1df30
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2a1df40
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
public:
    // XP2 declaration 0x2a1df80
    ~IndexList();
    // XP2 declaration 0x2a1dfd0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2a1e010
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void> &&);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &&);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> {
public:
    // XP2 declaration 0x206bec0
    void Reset(const int & value);
    // XP2 declaration 0x206c010
    int & operator[](int i);
    // XP2 declaration 0x206e040
    const int & operator[](int i) const;
    // XP2 declaration 0x206fe70
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x20703a0
    IndexList();
    // XP2 declaration 0x2070430
    // DWARF: IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&);
    // XP2 declaration 0x20704d0
    ~IndexList();
    // XP2 declaration 0x20704e0
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &);
    // XP2 declaration 0x2070560
    void Reset();
    // XP2 declaration 0x2070610
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2070620
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">> {
public:
    // XP2 declaration 0x20a0fb0
    IndexList(const int & init);
    // XP2 declaration 0x20a1010
    int & operator[](int i);
    // XP2 declaration 0x20a1050
    ~IndexList();
    // XP2 declaration 0x20a2ee0
    void Reset(const int & value);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">> {
public:
    // XP2 declaration 0x20a0e70
    IndexList();
    // XP2 declaration 0x20a0e80
    void Reset(const int & value);
    // XP2 declaration 0x20a0ec0
    int & operator[](int i);
    // XP2 declaration 0x20a0f00
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x20a0f10
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> end();
    // XP2 declaration 0x20a0f20
    ~IndexList();
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">> {
public:
    // XP2 declaration 0x20a0d00
    IndexList(const int & init);
    // XP2 declaration 0x20a0d50
    bool IsValidIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x20a0d70
    int & operator[](int i);
    // XP2 declaration 0x20a0db0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x20a0dc0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> end();
    // XP2 declaration 0x20a0dd0
    ~IndexList();
    // XP2 declaration 0x20a2cc0
    void Reset(const int & value);
    // XP2 declaration 0x20a2d20
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">> {
public:
    // XP2 declaration 0x2c4e9e0
    IndexList();
    // XP2 declaration 0x2c4ea40
    ~IndexList();
    // XP2 declaration 0x2c50190
    void Reset();
    // XP2 declaration 0x2c50240
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2c50250
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> {
public:
    // XP2 declaration 0x2b34d20
    void Reset(const int & value);
    // XP2 declaration 0x2b35260
    void Reset();
    // XP2 declaration 0x2b35680
    int & operator[](int i);
    // XP2 declaration 0x2b356c0
    const int & operator[](int i) const;
    // XP2 declaration 0x2b49c80
    IndexList();
    // XP2 declaration 0x2b4a810
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2b4a820
    ~IndexList();
    // XP2 declaration 0x2b4a900
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2b4a940
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> &&);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> & operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> &&);
private:
    // XP2 declaration 0x2b4e0d0
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
public:
    // XP2 declaration 0x2b50be0
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> &);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> {
public:
    // XP2 declaration 0x20028d0
    IndexList();
    // XP2 declaration 0x2002960
    void Reset(const int & value);
    // XP2 declaration 0x20029a0
    ~IndexList();
    // XP2 declaration 0x2002bf0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2002de0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator"> begin() const;
    // XP2 declaration 0x2002df0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator"> end() const;
    // XP2 declaration 0x2006e60
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &);
    // XP2 declaration 0x2006fa0
    void Reset();
private:
    // XP2 declaration 0x2006fb0
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
public:
    // XP2 declaration 0x2007150
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2007c60
    // DWARF: IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&);
    // XP2 declaration 0x2008450
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &&);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&);
    // XP2 declaration 0x216fa90
    // DWARF: IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void> &);
    IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &);
    // XP2 declaration 0x21d66e0
    const int & operator[](int i) const;
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> {
public:
    // XP2 declaration 0x2129a40
    IndexList();
    // XP2 declaration 0x2129a50
    ~IndexList();
    // XP2 declaration 0x212a140
    int & operator[](int i);
    // XP2 declaration 0x212cfe0
    // DWARF: IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &&);
    // XP2 declaration 0x2134180
    // DWARF: IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &);
    IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &);
    // XP2 declaration 0x21949e0
    IndexList(const int & init);
    // XP2 declaration 0x2194a60
    void Reset(const int & value);
    // XP2 declaration 0x2194aa0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2194ab0
    const int & operator[](int i) const;
    // XP2 declaration 0x2195050
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> &&);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> & operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &&);
    // XP2 declaration 0x21950d0
    void Reset();
    // XP2 declaration 0x2195180
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2195190
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> {
public:
    // XP2 declaration 0x2003b40
    IndexList();
    // XP2 declaration 0x2003c70
    ~IndexList();
    // XP2 declaration 0x2003e20
    void Reset(const int & value);
    // XP2 declaration 0x2004230
    int & operator[](int i);
    // XP2 declaration 0x2008d60
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> &);
    // XP2 declaration 0x2008de0
    void Reset();
    // XP2 declaration 0x2008e90
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
private:
    // XP2 declaration 0x2008ea0
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
public:
    // XP2 declaration 0x20096b0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x20bd120
    const int & operator[](int i) const;
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">> {
public:
    // XP2 declaration 0x20a10d0
    IndexList(const int & init);
    // XP2 declaration 0x20a1120
    int & operator[](int i);
    // XP2 declaration 0x20a1170
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x20a1180
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> end();
    // XP2 declaration 0x20a1190
    ~IndexList();
    // XP2 declaration 0x20a2f20
    void Reset(const int & value);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> {
public:
    // XP2 declaration 0x2129a30
    IndexList();
    // XP2 declaration 0x2129a60
    ~IndexList();
    // XP2 declaration 0x212cfc0
    // DWARF: IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&);
    // XP2 declaration 0x2134160
    // DWARF: IndexList(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &);
    // XP2 declaration 0x2194a20
    void Reset(const int & value);
    // XP2 declaration 0x2194ee0
    // DWARF: const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & get() const;
    // XP2 declaration 0x2194fa0
    void Reset();
private:
    // XP2 declaration 0x2195000
    // DWARF: std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void> DoReset<int>();
    xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> DoReset(xp2::Specialization<"int">);
public:
    // XP2 declaration 0x2195040
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x2195310
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &&);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&);
    // XP2 declaration 0x289a1a0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> begin();
    // XP2 declaration 0x289a1b0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator end();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> end();
    // XP2 declaration 0x28b2d70
    // DWARF: GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> & operator=(const GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> &);
    IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &);
    // XP2 declaration 0x2920e40
    IndexList(const int & init);
    // XP2 declaration 0x2dd8c80
    void Initialize(const int & init);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    int s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">> {
public:
    // XP2 declaration 0x26a8240
    // DWARF: const std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & operator[](int i) const;
    const xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >"> & operator[](int i) const;
    // XP2 declaration 0x26a8320
    // DWARF: std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > & operator[](int i);
    xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >"> & operator[](int i);
    // XP2 declaration 0x26a8410
    IndexList();
    // XP2 declaration 0x26a8430
    ~IndexList();
    // XP2 declaration 0x26a8bc0
    // DWARF: Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & edit();
    xp2::Type<"Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >"> & edit();
    // XP2 declaration 0x26a8bf0
    void Reset();
    // XP2 declaration 0x26a8c00
    // DWARF: const Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >"> & get() const;
private:
    xp2::Type<"Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b7680
    IndexList();
    // XP2 declaration 0x26b7690
    ~IndexList();
    // XP2 declaration 0x26b85a0
    // DWARF: unsigned int (*& operator[](int i))(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &);
    xp2::Type<"unsigned int (*&)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &)"> operator[](int i);
    // XP2 declaration 0x26b8a00
    // DWARF: void Reset(unsigned int (*const & value)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &));
    void Reset(xp2::Type<"unsigned int (*const &)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &)"> value);
private:
    xp2::Type<"Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b7720
    IndexList();
    // XP2 declaration 0x26b7730
    ~IndexList();
    // XP2 declaration 0x26b8560
    // DWARF: unsigned int (*& operator[](int i))(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &);
    xp2::Type<"unsigned int (*&)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &)"> operator[](int i);
    // XP2 declaration 0x26b8b00
    // DWARF: void Reset(unsigned int (*const & value)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &));
    void Reset(xp2::Type<"unsigned int (*const &)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &)"> value);
    // XP2 declaration 0x26b8b80
    // DWARF: const Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> > & get() const;
    const xp2::Type<"Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >"> & get() const;
private:
    xp2::Type<"Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &)"> s_Purgatory;  // 0x18
};

template<> class IndexList<xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">> {
public:
    // XP2 declaration 0x26b7700
    IndexList();
    // XP2 declaration 0x26b7710
    ~IndexList();
    // XP2 declaration 0x26b83c0
    // DWARF: void (*& operator[](int i))(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &);
    xp2::Type<"void (*&)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &)"> operator[](int i);
    // XP2 declaration 0x26b8ac0
    // DWARF: void Reset(void (*const & value)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &));
    void Reset(xp2::Type<"void (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &)"> value);
private:
    xp2::Type<"Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), Types::LinearAlloc::Default<1, 0> >"> m_data;  // 0x0
    xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &)"> s_Purgatory;  // 0x18
};

} // namespace GameCore
