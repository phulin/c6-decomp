#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Utilities {

template<> class WeightedVector<xp2::Type<"FixedPointT<8>, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x297ac90
    WeightedVector();
    // XP2 declaration 0x297ad10
    // DWARF: unsigned int push_back(const FixedPointT<8> & element, int iWeight);
    unsigned int push_back(const xp2::Type<"FixedPointT<8>"> & element, int iWeight);
    // XP2 declaration 0x297ad60
    int size() const;
    // XP2 declaration 0x297ae60
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2832da0
    WeightedVector();
    // XP2 declaration 0x2832dd0
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x2832e20
    // DWARF: unsigned int push_back(GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *const & element, int iWeight);
    unsigned int push_back(xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *const"> & element, int iWeight);
    // XP2 declaration 0x2832e70
    // DWARF: GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> * ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>"> * ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x2832f10
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator begin();
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator"> begin();
    // XP2 declaration 0x2832f20
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator end();
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::iterator"> end();
    // XP2 declaration 0x2832f40
    ~WeightedVector();
    // XP2 declaration 0x283e690
    int GetTotalWeight();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">> {
public:
    class WeightedElement;
    // XP2 declaration 0x203b990
    WeightedVector();
    // XP2 declaration 0x203b9a0
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x203b9b0
    unsigned int push_back(const GameCore::CivicTypes & element, int iWeight);
    // XP2 declaration 0x203b9f0
    int size() const;
    // XP2 declaration 0x203ba00
    // DWARF: GameCore::CivicTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::CivicTypes ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x203ba50
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x297ae90
    WeightedVector();
    // XP2 declaration 0x297aea0
    int size() const;
    // XP2 declaration 0x297aec0
    unsigned int push_back(const GameCore::CivicTypes & element, int iWeight);
    // XP2 declaration 0x297b010
    const GameCore::CivicTypes & GetElement(unsigned int iIndex) const;
    // XP2 declaration 0x297b020
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x297b030
    ~WeightedVector();
    // XP2 declaration 0x2c99490
    void clear();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2974840
    WeightedVector();
    // XP2 declaration 0x2974850
    unsigned int push_back(const GameCore::DirectionTypes & element, int iWeight);
    // XP2 declaration 0x2974890
    int size() const;
    // XP2 declaration 0x2974930
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2c4f9e0
    WeightedVector();
    // XP2 declaration 0x2c4f9f0
    unsigned int push_back(const GameCore::DiscussionTypes & element, int iWeight);
    // XP2 declaration 0x2c4faa0
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2704960
    WeightedVector();
    // XP2 declaration 0x2704980
    unsigned int push_back(const GameCore::DistrictTypes & element, int iWeight);
    // XP2 declaration 0x27049c0
    int size() const;
    // XP2 declaration 0x27049d0
    // DWARF: GameCore::DistrictTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::DistrictTypes ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x2704a20
    ~WeightedVector();
    // XP2 declaration 0x2c9a700
    void clear();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2c97120
    WeightedVector();
    // XP2 declaration 0x2c97130
    int size() const;
    // XP2 declaration 0x2c971b0
    ~WeightedVector();
    // XP2 declaration 0x2c971c0
    void clear();
    // XP2 declaration 0x2c971d0
    unsigned int push_back(const GameCore::GreatPersonClassTypes & element, int iWeight);
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">> {
public:
    class WeightedElement;
    // XP2 declaration 0x29d4190
    void clear();
    // XP2 declaration 0x29d41c0
    unsigned int push_back(const GameCore::GreatPersonIndividualTypes & element, int iWeight);
    // XP2 declaration 0x29d4200
    WeightedVector();
    // XP2 declaration 0x29d4210
    int size() const;
    // XP2 declaration 0x29d4270
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2df2a40
    WeightedVector();
    // XP2 declaration 0x2df2a90
    unsigned int push_back(const GameCore::NamedDesertTypes & element, int iWeight);
    // XP2 declaration 0x2df2ad0
    int size() const;
    // XP2 declaration 0x2df2b60
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2df2ca0
    WeightedVector();
    // XP2 declaration 0x2df2d00
    unsigned int push_back(const GameCore::NamedLakeTypes & element, int iWeight);
    // XP2 declaration 0x2df2d40
    int size() const;
    // XP2 declaration 0x2df2dd0
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2df2b70
    WeightedVector();
    // XP2 declaration 0x2df2bc0
    unsigned int push_back(const GameCore::NamedMountainTypes & element, int iWeight);
    // XP2 declaration 0x2df2c00
    int size() const;
    // XP2 declaration 0x2df2c90
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2df2de0
    WeightedVector();
    // XP2 declaration 0x2df2e40
    unsigned int push_back(const GameCore::NamedOceanTypes & element, int iWeight);
    // XP2 declaration 0x2df2e80
    int size() const;
    // XP2 declaration 0x2df2f10
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2dea210
    WeightedVector();
    // XP2 declaration 0x2dea280
    unsigned int push_back(const GameCore::NamedRiverTypes & element, int iWeight);
    // XP2 declaration 0x2dea2c0
    int size() const;
    // XP2 declaration 0x2dea350
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2df2f20
    WeightedVector();
    // XP2 declaration 0x2df2f80
    unsigned int push_back(const GameCore::NamedSeaTypes & element, int iWeight);
    // XP2 declaration 0x2df2fc0
    int size() const;
    // XP2 declaration 0x2df3050
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2dd9620
    WeightedVector();
    // XP2 declaration 0x2dd9670
    unsigned int push_back(const GameCore::NamedVolcanoTypes & element, int iWeight);
    // XP2 declaration 0x2dd96b0
    int size() const;
    // XP2 declaration 0x2dd9740
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2baabb0
    WeightedVector();
    // XP2 declaration 0x2baabc0
    unsigned int push_back(const GameCore::Player::RandomPromotionSelection & element, int iWeight);
    // XP2 declaration 0x2baac20
    int size() const;
    // XP2 declaration 0x2baad70
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x26a6170
    int size() const;
    // XP2 declaration 0x26a6180
    ~WeightedVector();
    // XP2 declaration 0x2708f60
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator begin() const;
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator"> begin() const;
    // XP2 declaration 0x2708f70
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator end() const;
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator"> end() const;
    // XP2 declaration 0x2709000
    // DWARF: WeightedVector(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
    WeightedVector(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> &);
    // XP2 declaration 0x28292e0
    WeightedVector();
    // XP2 declaration 0x28293c0
    void clear();
    // XP2 declaration 0x2829c00
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator begin();
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator"> begin();
    // XP2 declaration 0x2829c10
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator end();
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator"> end();
    // XP2 declaration 0x2829c20
    unsigned int push_back(const GameCore::PlayerTypes & element, int iWeight);
    // XP2 declaration 0x282a230
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x282b5c0
    // DWARF: GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> & operator=(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &);
    WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> & operator=(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">> &);
    // XP2 declaration 0x282b670
    void Read(Serialization::IStream & loadFrom);
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x213caf0
    WeightedVector();
    // XP2 declaration 0x213cb00
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x213cb10
    unsigned int push_back(const GameCore::PlotCoord & element, int iWeight);
    // XP2 declaration 0x213cb60
    void clear();
    // XP2 declaration 0x213cb70
    int size() const;
    // XP2 declaration 0x213cb80
    // DWARF: GameCore::PlotCoord ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::PlotCoord ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x213cc20
    ~WeightedVector();
    // XP2 declaration 0x213d080
    // DWARF: GameCore::PlotCoord ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::PlotCoord ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x2140980
    int GetTotalWeight();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x26a8cb0
    WeightedVector();
    // XP2 declaration 0x26a8cc0
    unsigned int push_back(const GameCore::QuestTypes & element, int iWeight);
    // XP2 declaration 0x26a8d00
    int size() const;
    // XP2 declaration 0x26a8d90
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x217a4b0
    WeightedVector();
    // XP2 declaration 0x217a4f0
    unsigned int push_back(const GameCore::ReligionTypes & element, int iWeight);
    // XP2 declaration 0x217a530
    int size() const;
    // XP2 declaration 0x217a540
    // DWARF: GameCore::ReligionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::ReligionTypes ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x217a590
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2c4f370
    WeightedVector();
    // XP2 declaration 0x2c4f390
    unsigned int push_back(const GameCore::ResolutionTypes & element, int iWeight);
    // XP2 declaration 0x2c4f3d0
    int size() const;
    // XP2 declaration 0x2c4f680
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2d85290
    WeightedVector();
    // XP2 declaration 0x2d852a0
    unsigned int push_back(const GameCore::ResourceTypes & element, int iWeight);
    // XP2 declaration 0x2d852e0
    // DWARF: GameCore::ResourceTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::ResourceTypes ChooseByWeight(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x2d85370
    ~WeightedVector();
    // XP2 declaration 0x2d85770
    int GetTotalWeight();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::TechTypes, 10">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2189e90
    WeightedVector();
    // XP2 declaration 0x2189ea0
    void clear();
    // XP2 declaration 0x2189eb0
    unsigned int push_back(const GameCore::TechTypes & element, int iWeight);
    // XP2 declaration 0x2189ef0
    int size() const;
    // XP2 declaration 0x2189f00
    // DWARF: GameCore::TechTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate * rndFcn, const char * szRollName);
    GameCore::TechTypes ChooseAtRandom(xp2::Type<"GameCore::Random::RandomNumberDelegate"> * rndFcn, const char * szRollName);
    // XP2 declaration 0x2189f50
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::TechTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2a2e650
    WeightedVector();
    // XP2 declaration 0x2a2e660
    int size() const;
    // XP2 declaration 0x2a2e680
    unsigned int push_back(const GameCore::TechTypes & element, int iWeight);
    // XP2 declaration 0x2a2e7d0
    const GameCore::TechTypes & GetElement(unsigned int iIndex) const;
    // XP2 declaration 0x2a2e7e0
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2a2e7f0
    ~WeightedVector();
    // XP2 declaration 0x2c99df0
    void clear();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x1fe5810
    WeightedVector();
    // XP2 declaration 0x1fe5820
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x1fe5880
    unsigned int push_back(const GameCore::UnitTypes & element, int iWeight);
    // XP2 declaration 0x1fe58c0
    int size() const;
    // XP2 declaration 0x1fe58d0
    const GameCore::UnitTypes & GetElement(unsigned int iIndex) const;
    // XP2 declaration 0x1fe58e0
    ~WeightedVector();
    // XP2 declaration 0x2c98820
    void clear();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x29db900
    WeightedVector();
    // XP2 declaration 0x29db960
    // DWARF: unsigned int push_back(const GameCore::Game::History::Moment *const & element, int iWeight);
    unsigned int push_back(const xp2::Type<"GameCore::Game::History::Moment *const"> & element, int iWeight);
    // XP2 declaration 0x29db9b0
    void StableSortItems();
    // XP2 declaration 0x29dba40
    int size() const;
    // XP2 declaration 0x29dba50
    // DWARF: const GameCore::Game::History::Moment *const & GetElement(unsigned int iIndex) const;
    const xp2::Type<"GameCore::Game::History::Moment *const"> & GetElement(unsigned int iIndex) const;
    // XP2 declaration 0x29dba60
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"const char *, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x294d220
    WeightedVector();
    // XP2 declaration 0x294d230
    // DWARF: unsigned int push_back(const char *const & element, int iWeight);
    unsigned int push_back(const xp2::Type<"char *const"> & element, int iWeight);
    // XP2 declaration 0x294d2d0
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<const char *, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"int, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x263cdb0
    WeightedVector();
    // XP2 declaration 0x263ce10
    unsigned int push_back(const int & element, int iWeight);
    // XP2 declaration 0x263ce70
    int size() const;
    // XP2 declaration 0x263cf30
    ~WeightedVector();
    // XP2 declaration 0x29fbac0
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x29fbc90
    // DWARF: GameCore::Utilities::WeightedVector<int, 1>::iterator begin();
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>::iterator"> begin();
    // XP2 declaration 0x29fbca0
    // DWARF: GameCore::Utilities::WeightedVector<int, 1>::iterator end();
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>::iterator"> end();
    // XP2 declaration 0x2a134d0
    void clear();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"int, 20">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2b079e0
    WeightedVector();
    // XP2 declaration 0x2b07a80
    unsigned int push_back(const int & element, int iWeight);
    // XP2 declaration 0x2b07ac0
    int size() const;
    // XP2 declaration 0x2b07b60
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 20>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"int, 30">> {
public:
    class WeightedElement;
    // XP2 declaration 0x297a9b0
    WeightedVector();
    // XP2 declaration 0x297aa50
    unsigned int push_back(const int & element, int iWeight);
    // XP2 declaration 0x297aa90
    int size() const;
    // XP2 declaration 0x297ab90
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 30>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"int, 50">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2b557b0
    WeightedVector();
    // XP2 declaration 0x2b557e0
    unsigned int push_back(const int & element, int iWeight);
    // XP2 declaration 0x2b55820
    int size() const;
    // XP2 declaration 0x2b558c0
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 50>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x29fee20
    WeightedVector();
    // XP2 declaration 0x29fee30
    // DWARF: unsigned int push_back(const std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > & element, int iWeight);
    unsigned int push_back(const xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >"> & element, int iWeight);
    // XP2 declaration 0x29fef70
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"unsigned int, 1">> {
public:
    class WeightedElement;
    // XP2 declaration 0x29fc9c0
    WeightedVector();
    // XP2 declaration 0x29fc9d0
    void reserve(unsigned int uiNewSize);
    // XP2 declaration 0x29fc9e0
    unsigned int push_back(const unsigned int & element, int iWeight);
    // XP2 declaration 0x29fcab0
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<unsigned int, 1>::ItemVectorType"> m_pItems;  // 0x0
};

template<> class WeightedVector<xp2::Type<"unsigned int, 25">> {
public:
    class WeightedElement;
    // XP2 declaration 0x2a02480
    WeightedVector();
    // XP2 declaration 0x2a02490
    unsigned int push_back(const unsigned int & element, int iWeight);
    // XP2 declaration 0x2a02560
    ~WeightedVector();
private:
    xp2::Type<"GameCore::Utilities::WeightedVector<unsigned int, 25>::ItemVectorType"> m_pItems;  // 0x0
};

class WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedElement {
public:
    // XP2 declaration 0x297f860
    WeightedElement();
    // XP2 declaration 0x297f9f0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"FixedPointT<8>, 1">>::WeightedElement & source);
private:
    xp2::Type<"FixedPointT<8>"> m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedElement {
public:
    // XP2 declaration 0x283e4e0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int> *, 1">>::WeightedElement & source);
    // XP2 declaration 0x283e510
    WeightedElement();
private:
    xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>"> * m_Element;  // 0x0
    int m_iWeight;  // 0x8
};

class WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedElement {
public:
    // XP2 declaration 0x2053a20
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::CivicTypes, 10">>::WeightedElement & source);
    // XP2 declaration 0x2053a30
    WeightedElement();
private:
    GameCore::CivicTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2980280
    WeightedElement();
    // XP2 declaration 0x2980400
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::CivicTypes, 1">>::WeightedElement & source);
private:
    GameCore::CivicTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2976610
    WeightedElement();
    // XP2 declaration 0x2976790
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::DirectionTypes, 1">>::WeightedElement & source);
private:
    GameCore::DirectionTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2c55100
    WeightedElement();
    // XP2 declaration 0x2c55280
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::DiscussionTypes, 1">>::WeightedElement & source);
private:
    GameCore::DiscussionTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2704cc0
    WeightedElement();
    // XP2 declaration 0x2704e40
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::DistrictTypes, 1">>::WeightedElement & source);
private:
    GameCore::DistrictTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2c974d0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::GreatPersonClassTypes, 1">>::WeightedElement & source);
    // XP2 declaration 0x2c975f0
    WeightedElement();
private:
    GameCore::GreatPersonClassTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedElement {
public:
    // XP2 declaration 0x29d9330
    WeightedElement();
    // XP2 declaration 0x29d94b0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::GreatPersonIndividualTypes, 10">>::WeightedElement & source);
private:
    GameCore::GreatPersonIndividualTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2df8df0
    WeightedElement();
    // XP2 declaration 0x2df8f70
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedDesertTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedDesertTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2df95b0
    WeightedElement();
    // XP2 declaration 0x2df9730
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedLakeTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedLakeTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2df91d0
    WeightedElement();
    // XP2 declaration 0x2df9350
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedMountainTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedMountainTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2df9990
    WeightedElement();
    // XP2 declaration 0x2df9b10
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedOceanTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedOceanTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2ded0a0
    WeightedElement();
    // XP2 declaration 0x2ded220
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedRiverTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedRiverTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2df9d70
    WeightedElement();
    // XP2 declaration 0x2df9ef0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedSeaTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedSeaTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2de3940
    WeightedElement();
    // XP2 declaration 0x2de3ac0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::NamedVolcanoTypes, 1">>::WeightedElement & source);
private:
    GameCore::NamedVolcanoTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedElement {
public:
    // XP2 declaration 0x2bb94e0
    WeightedElement();
    // XP2 declaration 0x2bb96a0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::Player::RandomPromotionSelection, 20">>::WeightedElement & source);
private:
    xp2::Type<"GameCore::Player::RandomPromotionSelection"> m_Element;  // 0x0
    int m_iWeight;  // 0x8
};

class WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2708f80
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::PlayerTypes, 1">>::WeightedElement & source);
    // XP2 declaration 0x282a350
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x282b7b0
    WeightedElement();
    // XP2 declaration 0x282b7c0
    void Read(Serialization::IStream & loadFrom);
private:
    GameCore::PlayerTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2140770
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::PlotCoord, 1">>::WeightedElement & source);
    // XP2 declaration 0x2140790
    WeightedElement();
private:
    GameCore::PlotCoord m_Element;  // 0x0
    int m_iWeight;  // 0x8
};

class WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x26ab970
    WeightedElement();
    // XP2 declaration 0x26abaf0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::QuestTypes, 1">>::WeightedElement & source);
private:
    GameCore::QuestTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2182590
    WeightedElement();
    // XP2 declaration 0x2182710
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::ReligionTypes, 1">>::WeightedElement & source);
private:
    GameCore::ReligionTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2c547a0
    WeightedElement();
    // XP2 declaration 0x2c54920
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::ResolutionTypes, 1">>::WeightedElement & source);
private:
    GameCore::ResolutionTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2d85530
    WeightedElement();
    // XP2 declaration 0x2d856b0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::ResourceTypes, 1">>::WeightedElement & source);
private:
    GameCore::ResourceTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedElement {
public:
    // XP2 declaration 0x2190ed0
    WeightedElement();
    // XP2 declaration 0x2191050
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::TechTypes, 10">>::WeightedElement & source);
private:
    GameCore::TechTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x2a31350
    WeightedElement();
    // XP2 declaration 0x2a314d0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::TechTypes, 1">>::WeightedElement & source);
private:
    GameCore::TechTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedElement {
public:
    // XP2 declaration 0x1ffa930
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"GameCore::UnitTypes, 1">>::WeightedElement & source);
    // XP2 declaration 0x1ffa940
    WeightedElement();
private:
    GameCore::UnitTypes m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement {
public:
    // XP2 declaration 0x29de200
    WeightedElement();
    // XP2 declaration 0x29de380
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement & source);
    // XP2 declaration 0x29debc0
    // DWARF: bool operator<(const GameCore::Utilities::WeightedVector<const GameCore::Game::History::Moment *, 1>::WeightedElement & b2) const;
    bool operator<(const WeightedVector<xp2::Type<"const GameCore::Game::History::Moment *, 1">>::WeightedElement & b2) const;
private:
    const GameCore::Game::History::Moment * m_Element;  // 0x0
    int m_iWeight;  // 0x8
};

class WeightedVector<xp2::Type<"const char *, 1">>::WeightedElement {
public:
    // XP2 declaration 0x294d620
    WeightedElement();
    // XP2 declaration 0x294d7a0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<const char *, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"const char *, 1">>::WeightedElement & source);
private:
    const char * m_Element;  // 0x0
    int m_iWeight;  // 0x8
};

class WeightedVector<xp2::Type<"int, 1">>::WeightedElement {
public:
    // XP2 declaration 0x263ece0
    WeightedElement();
    // XP2 declaration 0x263ee60
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"int, 1">>::WeightedElement & source);
private:
    int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"int, 20">>::WeightedElement {
public:
    // XP2 declaration 0x2b08d00
    WeightedElement();
    // XP2 declaration 0x2b08eb0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<int, 20>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"int, 20">>::WeightedElement & source);
private:
    int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"int, 30">>::WeightedElement {
public:
    // XP2 declaration 0x297f350
    WeightedElement();
    // XP2 declaration 0x297f500
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<int, 30>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"int, 30">>::WeightedElement & source);
private:
    int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"int, 50">>::WeightedElement {
public:
    // XP2 declaration 0x2b55cc0
    WeightedElement();
    // XP2 declaration 0x2b55e70
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<int, 50>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"int, 50">>::WeightedElement & source);
private:
    int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement {
public:
    // XP2 declaration 0x29ff040
    WeightedElement();
    // XP2 declaration 0x29ff0a0
    ~WeightedElement();
    // XP2 declaration 0x29ff1e0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement & source);
    // XP2 declaration 0x29ff3d0
    // DWARF: GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement & operator=(const GameCore::Utilities::WeightedVector<std::__1::basic_string<char>, 1>::WeightedElement &);
    WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement & operator=(const WeightedVector<xp2::Type<"std::__1::basic_string<char>, 1">>::WeightedElement &);
private:
    xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >"> m_Element;  // 0x0
    int m_iWeight;  // 0x18
};

class WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedElement {
public:
    // XP2 declaration 0x29fe960
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<unsigned int, 1>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"unsigned int, 1">>::WeightedElement & source);
    // XP2 declaration 0x29fe9d0
    WeightedElement();
private:
    unsigned int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

class WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedElement {
public:
    // XP2 declaration 0x2a045f0
    WeightedElement();
    // XP2 declaration 0x2a047a0
    // DWARF: WeightedElement(const GameCore::Utilities::WeightedVector<unsigned int, 25>::WeightedElement & source);
    WeightedElement(const WeightedVector<xp2::Type<"unsigned int, 25">>::WeightedElement & source);
private:
    unsigned int m_Element;  // 0x0
    int m_iWeight;  // 0x4
};

} // namespace xp2::GameCore::Utilities
