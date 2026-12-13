#pragma once

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1> {
private:
    /* template argument T = GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2832da0
    WeightedVector();
    // XP2 declaration 0x2832f40
    ~WeightedVector();
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *const & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x283e690
    int GetTotalWeight();
    // XP2 declaration 0x2832e20
    unsigned int push_back(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *const & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x2832dd0
    void reserve(uint uiNewSize);
    // No separate body
    int size() const;
    // XP2 declaration 0x2832f10
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::const_iterator begin() const;
    // XP2 declaration 0x2832f20
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2832e70
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement {
public:
    // XP2 declaration 0x283e510
    WeightedElement();
    // XP2 declaration 0x283e4e0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x8
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>
namespace GameCore::Utilities {
class WeightedVector<GameCore::CivicTypes, 10> {
private:
    /* template argument T = GameCore::CivicTypes */
    /* template argument Nui = 10 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement, 10>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement *;
public:
    // XP2 declaration 0x203b990
    WeightedVector();
    // XP2 declaration 0x203ba50
    ~WeightedVector();
    // No separate body
    const GameCore::CivicTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x203b9b0
    unsigned int push_back(const GameCore::CivicTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x203b9a0
    void reserve(uint uiNewSize);
    // XP2 declaration 0x203b9f0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::CivicTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x203ba00
    GameCore::CivicTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::CivicTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::CivicTypes, 10>::WeightedElement {
public:
    // XP2 declaration 0x2053a30
    WeightedElement();
    // XP2 declaration 0x2053a20
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::CivicTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::DirectionTypes, 1> {
private:
    /* template argument T = GameCore::DirectionTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2974840
    WeightedVector();
    // XP2 declaration 0x2974930
    ~WeightedVector();
    // No separate body
    const GameCore::DirectionTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2976860  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2974850
    unsigned int push_back(const GameCore::DirectionTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2974890
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::DirectionTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::DirectionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::DirectionTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x29748a0  stock weighted
    GameCore::DirectionTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::DirectionTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2976610
    WeightedElement();
    // XP2 declaration 0x2976790
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::DirectionTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::DiscussionTypes, 1> {
private:
    /* template argument T = GameCore::DiscussionTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2c4f9e0
    WeightedVector();
    // XP2 declaration 0x2c4faa0
    ~WeightedVector();
    // No separate body
    const GameCore::DiscussionTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2c4f9f0
    unsigned int push_back(const GameCore::DiscussionTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::DiscussionTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::DiscussionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2c4fa30  stock weighted
    GameCore::DiscussionTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::DiscussionTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::DiscussionTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2c55100
    WeightedElement();
    // XP2 declaration 0x2c55280
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::DiscussionTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::DistrictTypes, 1> {
private:
    /* template argument T = GameCore::DistrictTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2704960
    WeightedVector();
    // XP2 declaration 0x2704a20
    ~WeightedVector();
    // No separate body
    const GameCore::DistrictTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2bea640  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2704980
    unsigned int push_back(const GameCore::DistrictTypes & element, int iWeight);
    // XP2 declaration 0x2c9a700
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x27049c0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::DistrictTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x27049d0
    GameCore::DistrictTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // XP2 declaration 0x2c9a690  stock weighted
    GameCore::DistrictTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // XP2 declaration 0x2bea460  stock weighted
    GameCore::DistrictTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::DistrictTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2704cc0
    WeightedElement();
    // XP2 declaration 0x2704e40
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::GreatPersonClassTypes, 1> {
private:
    /* template argument T = GameCore::GreatPersonClassTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2c97120
    WeightedVector();
    // XP2 declaration 0x2c971b0
    ~WeightedVector();
    // No separate body
    const GameCore::GreatPersonClassTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2c971d0
    unsigned int push_back(const GameCore::GreatPersonClassTypes & element, int iWeight);
    // XP2 declaration 0x2c971c0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2c97130
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::GreatPersonClassTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonClassTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2c97140  stock weighted
    GameCore::GreatPersonClassTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::GreatPersonClassTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonClassTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2c975f0
    WeightedElement();
    // XP2 declaration 0x2c974d0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::GreatPersonClassTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedDesertTypes, 1> {
private:
    /* template argument T = GameCore::NamedDesertTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2df2a40
    WeightedVector();
    // XP2 declaration 0x2df2b60
    ~WeightedVector();
    // No separate body
    const GameCore::NamedDesertTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2df2a90
    unsigned int push_back(const GameCore::NamedDesertTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2df2ad0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedDesertTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2df2b10  stock weighted
    GameCore::NamedDesertTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedDesertTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedDesertTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedDesertTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2df8df0
    WeightedElement();
    // XP2 declaration 0x2df8f70
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedDesertTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedLakeTypes, 1> {
private:
    /* template argument T = GameCore::NamedLakeTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2df2ca0
    WeightedVector();
    // XP2 declaration 0x2df2dd0
    ~WeightedVector();
    // No separate body
    const GameCore::NamedLakeTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2df2d00
    unsigned int push_back(const GameCore::NamedLakeTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2df2d40
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedLakeTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2df2d80  stock weighted
    GameCore::NamedLakeTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedLakeTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedLakeTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedLakeTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2df95b0
    WeightedElement();
    // XP2 declaration 0x2df9730
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedLakeTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedMountainTypes, 1> {
private:
    /* template argument T = GameCore::NamedMountainTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2df2b70
    WeightedVector();
    // XP2 declaration 0x2df2c90
    ~WeightedVector();
    // No separate body
    const GameCore::NamedMountainTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2df2bc0
    unsigned int push_back(const GameCore::NamedMountainTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2df2c00
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedMountainTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2df2c40  stock weighted
    GameCore::NamedMountainTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedMountainTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedMountainTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedMountainTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2df91d0
    WeightedElement();
    // XP2 declaration 0x2df9350
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedMountainTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedOceanTypes, 1> {
private:
    /* template argument T = GameCore::NamedOceanTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2df2de0
    WeightedVector();
    // XP2 declaration 0x2df2f10
    ~WeightedVector();
    // No separate body
    const GameCore::NamedOceanTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2df2e40
    unsigned int push_back(const GameCore::NamedOceanTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2df2e80
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedOceanTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2df2ec0  stock weighted
    GameCore::NamedOceanTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedOceanTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedOceanTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedOceanTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2df9990
    WeightedElement();
    // XP2 declaration 0x2df9b10
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedOceanTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedSeaTypes, 1> {
private:
    /* template argument T = GameCore::NamedSeaTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2df2f20
    WeightedVector();
    // XP2 declaration 0x2df3050
    ~WeightedVector();
    // No separate body
    const GameCore::NamedSeaTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2df2f80
    unsigned int push_back(const GameCore::NamedSeaTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2df2fc0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedSeaTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2df3000  stock weighted
    GameCore::NamedSeaTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedSeaTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedSeaTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedSeaTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2df9d70
    WeightedElement();
    // XP2 declaration 0x2df9ef0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedSeaTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedVolcanoTypes, 1> {
private:
    /* template argument T = GameCore::NamedVolcanoTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2dd9620
    WeightedVector();
    // XP2 declaration 0x2dd9740
    ~WeightedVector();
    // No separate body
    const GameCore::NamedVolcanoTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2dd9670
    unsigned int push_back(const GameCore::NamedVolcanoTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2dd96b0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedVolcanoTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2dd96f0  stock weighted
    GameCore::NamedVolcanoTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::NamedVolcanoTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedVolcanoTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedVolcanoTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2de3940
    WeightedElement();
    // XP2 declaration 0x2de3ac0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedVolcanoTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::PlotCoord, 1> {
private:
    /* template argument T = GameCore::PlotCoord */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement *;
public:
    // XP2 declaration 0x213caf0
    WeightedVector();
    // XP2 declaration 0x213cc20
    ~WeightedVector();
    // No separate body
    const GameCore::PlotCoord & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2140980
    int GetTotalWeight();
    // XP2 declaration 0x213cb10
    unsigned int push_back(const GameCore::PlotCoord & element, int iWeight);
    // XP2 declaration 0x213cb60
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x213cb00
    void reserve(uint uiNewSize);
    // XP2 declaration 0x213cb70
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::PlotCoord ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x213d080
    GameCore::PlotCoord ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::PlotCoord RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x213cb80
    GameCore::PlotCoord ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::PlotCoord ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::PlotCoord, 1>::WeightedElement {
public:
    // XP2 declaration 0x2140790
    WeightedElement();
    // XP2 declaration 0x2140770
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::PlotCoord m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x8
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::ReligionTypes, 1> {
private:
    /* template argument T = GameCore::ReligionTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x217a4b0
    WeightedVector();
    // XP2 declaration 0x217a590
    ~WeightedVector();
    // No separate body
    const GameCore::ReligionTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x217a4f0
    unsigned int push_back(const GameCore::ReligionTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x217a530
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::ReligionTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x217a540
    GameCore::ReligionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::ReligionTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ReligionTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ReligionTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2182590
    WeightedElement();
    // XP2 declaration 0x2182710
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::ReligionTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::ResourceTypes, 1> {
private:
    /* template argument T = GameCore::ResourceTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2d85290
    WeightedVector();
    // XP2 declaration 0x2d85370
    ~WeightedVector();
    // No separate body
    const GameCore::ResourceTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2d85770
    int GetTotalWeight();
    // XP2 declaration 0x2d852a0
    unsigned int push_back(const GameCore::ResourceTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::ResourceTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResourceTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResourceTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2d852e0
    GameCore::ResourceTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::ResourceTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2d85530
    WeightedElement();
    // XP2 declaration 0x2d856b0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::ResourceTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>
namespace GameCore::Utilities {
class WeightedVector<GameCore::TechTypes, 10> {
private:
    /* template argument T = GameCore::TechTypes */
    /* template argument Nui = 10 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement, 10>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement *;
public:
    // XP2 declaration 0x2189e90
    WeightedVector();
    // XP2 declaration 0x2189f50
    ~WeightedVector();
    // No separate body
    const GameCore::TechTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2189eb0
    unsigned int push_back(const GameCore::TechTypes & element, int iWeight);
    // XP2 declaration 0x2189ea0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2189ef0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::TechTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2189f00
    GameCore::TechTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::TechTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::TechTypes, 10>::WeightedElement {
public:
    // XP2 declaration 0x2190ed0
    WeightedElement();
    // XP2 declaration 0x2191050
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::TechTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::UnitTypes, 1> {
private:
    /* template argument T = GameCore::UnitTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x1fe5810
    WeightedVector();
    // XP2 declaration 0x1fe58e0
    ~WeightedVector();
    // XP2 declaration 0x1fe58d0
    const GameCore::UnitTypes & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x1fe5880
    unsigned int push_back(const GameCore::UnitTypes & element, int iWeight);
    // XP2 declaration 0x2c98820
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x1fe5820
    void reserve(uint uiNewSize);
    // XP2 declaration 0x1fe58c0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::UnitTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::UnitTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2c987b0  stock weighted
    GameCore::UnitTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    GameCore::UnitTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::UnitTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::UnitTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x1ffa940
    WeightedElement();
    // XP2 declaration 0x1ffa930
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::UnitTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>
namespace GameCore::Utilities {
class WeightedVector<const GameCore::Game::History::Moment *, 1> {
private:
    /* template argument T = const GameCore::Game::History::Moment * */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement *;
public:
    // XP2 declaration 0x29db900
    WeightedVector();
    // XP2 declaration 0x29dba60
    ~WeightedVector();
    // XP2 declaration 0x29dba50
    const GameCore::Game::History::Moment *const & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x29db960
    unsigned int push_back(const GameCore::Game::History::Moment *const & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x29dba40
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::iterator erase(GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::iterator);
    // No separate body
    void SortItems();
    // XP2 declaration 0x29db9b0
    void StableSortItems();
    // No separate body
    const GameCore::Game::History::Moment * ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const GameCore::Game::History::Moment * ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const GameCore::Game::History::Moment * RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const GameCore::Game::History::Moment * ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const GameCore::Game::History::Moment * ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement {
public:
    // XP2 declaration 0x29de200
    WeightedElement();
    // XP2 declaration 0x29de380
    WeightedElement(const GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    const GameCore::Game::History::Moment * m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x8
    // XP2 declaration 0x29debc0
    bool operator<(const GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement & b2) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<const char *, 1>
namespace GameCore::Utilities {
class WeightedVector<const char *, 1> {
private:
    /* template argument T = const char * */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement *;
public:
    // XP2 declaration 0x294d220
    WeightedVector();
    // XP2 declaration 0x294d2d0
    ~WeightedVector();
    // No separate body
    const char *const & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x294d230
    unsigned int push_back(const char *const & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const char *, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<const char *, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const char *, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<const char *, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<const char *, 1>::iterator erase(GameCore::Utilities::WeightedVector<const char *, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    const char * ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x294d280  stock weighted
    const char * ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    const char * RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const char * ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    const char * ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<const char *, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<const char *, 1>::WeightedElement {
public:
    // XP2 declaration 0x294d620
    WeightedElement();
    // XP2 declaration 0x294d7a0
    WeightedElement(const GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    const char * m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x8
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 20>
namespace GameCore::Utilities {
class WeightedVector<int, 20> {
private:
    /* template argument T = int */
    /* template argument Nui = 20 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<int, 20>::WeightedElement, 20>;
    using iterator = GameCore::Utilities::WeightedVector<int, 20>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<int, 20>::WeightedElement *;
public:
    // XP2 declaration 0x2b079e0
    WeightedVector();
    // XP2 declaration 0x2b07b60
    ~WeightedVector();
    // No separate body
    const int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2b08f80  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2b07a80
    unsigned int push_back(const int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2b07ac0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 20>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 20>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 20>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 20>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 20>::iterator erase(GameCore::Utilities::WeightedVector<int, 20>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2b07ad0  stock weighted
    int ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<int, 20>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 20>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<int, 20>::WeightedElement {
public:
    // XP2 declaration 0x2b08d00
    WeightedElement();
    // XP2 declaration 0x2b08eb0
    WeightedElement(const GameCore::Utilities::WeightedVector<int, 20>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<int, 20>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>
namespace GameCore::Utilities {
class WeightedVector<std::__1::basic_string<char>, 1> {
private:
    /* template argument T = std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement *;
public:
    // XP2 declaration 0x29fee20
    WeightedVector();
    // XP2 declaration 0x29fef70
    ~WeightedVector();
    // No separate body
    const std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x29ff330  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x29fee30
    unsigned int push_back(const std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::iterator erase(GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x29feea0  stock weighted
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement {
public:
    // XP2 declaration 0x29ff0a0
    ~WeightedElement();
    // XP2 declaration 0x29ff3d0
    GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement & operator=(const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement &);
    // XP2 declaration 0x29ff040
    WeightedElement();
    // XP2 declaration 0x29ff1e0
    WeightedElement(const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x18
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<unsigned int, 1>
namespace GameCore::Utilities {
class WeightedVector<unsigned int, 1> {
private:
    /* template argument T = unsigned int */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement *;
public:
    // XP2 declaration 0x29fc9c0
    WeightedVector();
    // XP2 declaration 0x29fcab0
    ~WeightedVector();
    // No separate body
    const unsigned int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x29feb50  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x29fc9e0
    unsigned int push_back(const unsigned int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x29fc9d0
    void reserve(uint uiNewSize);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 1>::iterator erase(GameCore::Utilities::WeightedVector<unsigned int, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    unsigned int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    unsigned int ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    unsigned int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x29fca20  stock weighted
    unsigned int ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    unsigned int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<unsigned int, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<unsigned int, 1>::WeightedElement {
public:
    // XP2 declaration 0x29fe9d0
    WeightedElement();
    // XP2 declaration 0x29fe960
    WeightedElement(const GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    unsigned int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<unsigned int, 25>
namespace GameCore::Utilities {
class WeightedVector<unsigned int, 25> {
private:
    /* template argument T = unsigned int */
    /* template argument Nui = 25 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement, 25>;
    using iterator = GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement *;
public:
    // XP2 declaration 0x2a02480
    WeightedVector();
    // XP2 declaration 0x2a02560
    ~WeightedVector();
    // No separate body
    const unsigned int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x2a04860  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2a02490
    unsigned int push_back(const unsigned int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // No separate body
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 25>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 25>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 25>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 25>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<unsigned int, 25>::iterator erase(GameCore::Utilities::WeightedVector<unsigned int, 25>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    unsigned int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    unsigned int ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    unsigned int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x2a024d0  stock weighted
    unsigned int ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    // No separate body
    unsigned int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<unsigned int, 25>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<unsigned int, 25>::WeightedElement {
public:
    // XP2 declaration 0x2a045f0
    WeightedElement();
    // XP2 declaration 0x2a047a0
    WeightedElement(const GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    unsigned int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>
namespace GameCore::Utilities {
class WeightedVector<FixedPointT<8>, 1> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement *;
public:
    // XP2 declaration 0x297ac90
    WeightedVector();
    // XP2 declaration 0x297ae60
    ~WeightedVector();
    // No separate body
    const FixedPointT<8> & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x297ad10
    unsigned int push_back(const FixedPointT<8> & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297ad60
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator erase(GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    FixedPointT<8> ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::CivicTypes, 1> {
private:
    /* template argument T = GameCore::CivicTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x297ae90
    WeightedVector();
    // XP2 declaration 0x297b030
    ~WeightedVector();
    // XP2 declaration 0x297b010
    const GameCore::CivicTypes & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // XP2 declaration 0x297b020
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2980620  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x297aec0
    unsigned int push_back(const GameCore::CivicTypes & element, int iWeight);
    // XP2 declaration 0x2c99490
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297aea0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::CivicTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>
namespace GameCore::Utilities {
class WeightedVector<GameCore::GreatPersonIndividualTypes, 10> {
private:
    /* template argument T = GameCore::GreatPersonIndividualTypes */
    /* template argument Nui = 10 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement *;
public:
    // XP2 declaration 0x29d4200
    WeightedVector();
    // XP2 declaration 0x29d4270
    ~WeightedVector();
    // No separate body
    const GameCore::GreatPersonIndividualTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x29d41c0
    unsigned int push_back(const GameCore::GreatPersonIndividualTypes & element, int iWeight);
    // XP2 declaration 0x29d4190
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x29d4210
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedRiverTypes, 1> {
private:
    /* template argument T = GameCore::NamedRiverTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2dea210
    WeightedVector();
    // XP2 declaration 0x2dea350
    ~WeightedVector();
    // No separate body
    const GameCore::NamedRiverTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2dea280
    unsigned int push_back(const GameCore::NamedRiverTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2dea2c0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedRiverTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::PlayerTypes, 1> {
private:
    /* template argument T = GameCore::PlayerTypes */
    /* template argument Nui = 1 */
public:
    // XP2 declaration 0x2709000
    WeightedVector(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
    // XP2 declaration 0x282b5c0
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> & operator=(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
private:
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x28292e0
    WeightedVector();
    // XP2 declaration 0x26a6180
    ~WeightedVector();
    // No separate body
    const GameCore::PlayerTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2829c20
    unsigned int push_back(const GameCore::PlayerTypes & element, int iWeight);
    // XP2 declaration 0x28293c0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x26a6170
    int size() const;
    // XP2 declaration 0x2829c00
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator begin();
    // XP2 declaration 0x2708f60
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator begin() const;
    // XP2 declaration 0x2829c10
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator end();
    // XP2 declaration 0x2708f70
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    GameCore::PlayerTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::PlayerTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // XP2 declaration 0x282b670
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x282a230
    void Write(Serialization::OStream & saveTo) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x282b7b0
    WeightedElement();
    // XP2 declaration 0x2708f80
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement & source);
    // XP2 declaration 0x282b7c0
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x282a350
    void Write(Serialization::OStream & saveTo) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::QuestTypes, 1> {
private:
    /* template argument T = GameCore::QuestTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x26a8cb0
    WeightedVector();
    // XP2 declaration 0x26a8d90
    ~WeightedVector();
    // No separate body
    const GameCore::QuestTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x26a8cc0
    unsigned int push_back(const GameCore::QuestTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x26a8d00
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::QuestTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::QuestTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::ResolutionTypes, 1> {
private:
    /* template argument T = GameCore::ResolutionTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2c4f370
    WeightedVector();
    // XP2 declaration 0x2c4f680
    ~WeightedVector();
    // No separate body
    const GameCore::ResolutionTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2c4f390
    unsigned int push_back(const GameCore::ResolutionTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2c4f3d0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::ResolutionTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::TechTypes, 1> {
private:
    /* template argument T = GameCore::TechTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2a2e650
    WeightedVector();
    // XP2 declaration 0x2a2e7f0
    ~WeightedVector();
    // XP2 declaration 0x2a2e7d0
    const GameCore::TechTypes & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // XP2 declaration 0x2a2e7e0
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2a316f0  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x2a2e680
    unsigned int push_back(const GameCore::TechTypes & element, int iWeight);
    // XP2 declaration 0x2c99df0
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2a2e660
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::TechTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::TechTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 1>
namespace GameCore::Utilities {
class WeightedVector<int, 1> {
private:
    /* template argument T = int */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<int, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<int, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement *;
public:
    // XP2 declaration 0x263cdb0
    WeightedVector();
    // XP2 declaration 0x263cf30
    ~WeightedVector();
    // No separate body
    const int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // XP2 declaration 0x263ce10
    unsigned int push_back(const int & element, int iWeight);
    // XP2 declaration 0x2a134d0
    void clear();
    // No separate body
    void resize(uint);
    // XP2 declaration 0x29fbac0
    void reserve(uint uiNewSize);
    // XP2 declaration 0x263ce70
    int size() const;
    // XP2 declaration 0x29fbc90
    GameCore::Utilities::WeightedVector<int, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 1>::const_iterator begin() const;
    // XP2 declaration 0x29fbca0
    GameCore::Utilities::WeightedVector<int, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 1>::iterator erase(GameCore::Utilities::WeightedVector<int, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<int, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 30>
namespace GameCore::Utilities {
class WeightedVector<int, 30> {
private:
    /* template argument T = int */
    /* template argument Nui = 30 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<int, 30>::WeightedElement, 30>;
    using iterator = GameCore::Utilities::WeightedVector<int, 30>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<int, 30>::WeightedElement *;
public:
    // XP2 declaration 0x297a9b0
    WeightedVector();
    // XP2 declaration 0x297ab90
    ~WeightedVector();
    // No separate body
    const int & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x297aa50
    unsigned int push_back(const int & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297aa90
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<int, 30>::iterator erase(GameCore::Utilities::WeightedVector<int, 30>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    int ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    int ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<int, 30>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold
