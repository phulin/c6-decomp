#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::NameManager
namespace GameCore::Game {
class NameManager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2a02570
    // XP2 declaration 0x2a025b0
    virtual ~NameManager();  // virtual slot 0
    // XP2 declaration 0x29ff870
    static const GameCore::Game::NameManager & Get();
    // XP2 declaration 0x29ff890
    static GameCore::Game::NameManager & Edit();
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    // XP2 declaration 0x29ff8b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29ff930
    static GameCore::Game::NameManager * CreateComponent();
    // XP2 declaration 0x29ff9a0  stock constructor
    NameManager();
    // XP2 declaration 0x29ffad0  stock conditional
    virtual void Initialize(GameCore::Game::IInstance * pkParent);  // virtual slot 2
    // XP2 declaration 0x29ffca0
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x29ffd10
    virtual void Reset();  // virtual slot 4
    // XP2 declaration 0x29ffd40  stock conditional
    void GenerateCityName(const GameCore::Player::Instance & player, bool isCapital, const GameCore::PlotCoord & location, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00c30
    bool GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    // XP2 declaration 0x2a00d20
    uint GetUnitNamePrefix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00da0
    uint GetUnitNameSuffix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00eb0
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    // XP2 declaration 0x2a01040
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    // XP2 declaration 0x2a00150  stock conditional
    void MarkCityNamedAsUsed(const GameCore::LocalizationString & cityName);
    // XP2 declaration 0x2a00aa0  stock conditional
    void MarkCityNamedAsUnused(const GameCore::LocalizationString & cityName);
protected:
    // XP2 declaration 0x29ffe40  stock conditional
    bool GenerateCityName(const char * szCivilization, const char * szLeader, const char * szContinent, bool isCapital, int32_t randomDepth, GameCore::LocalizationString & cityName);
    // XP2 declaration 0x29fff70  stock conditional
    bool FindCapitalCityName(Database::IDatabaseConnection1 * db, bool isCapital, const char * szCivilization, const char * szLeader, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00190  stock conditional
    void GetPossibleCityNames(Database::IDatabaseConnection1 * db, const char * szCivilization, const char * szLeader, const char * szContinent, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection);
    // XP2 declaration 0x2a00570  stock conditional
    bool GetFirstUnusedCivilizationCityName(Database::IDatabaseConnection1 * db, const char * szContinent, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00560
    bool CanUseUnusedCivilizationCityNames() const;
    // XP2 declaration 0x2a00460  stock conditional
    void RemoveDuplicates(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & names) const;
    // XP2 declaration 0x2a004b0  stock conditional
    void RemoveCityNamesInUse(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & names) const;
    // XP2 declaration 0x2a00980  stock conditional
    bool CityNameWasUsed(const GameCore::LocalizationString & cityName) const;
    // XP2 declaration 0x2a00500  stock conditional
    bool PickWeightedRandomName(Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection, int32_t maxRandomDepth, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00b40  stock conditional
    bool PickWeightedRandomName(const Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & collection, GameCore::LocalizationString & name);
private:
    FAutoArchiveClassContainer<GameCore::Game::NameManager> m_syncArchive;  // offset 0x18
    bool m_bSkipContinentSearches;  // offset 0xb0
    FAutoVariable<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::NameManager> m_UsedCityNames;  // offset 0xb8
    std::__1::vector<std::__1::tuple<unsigned int, String::BasicT<String::BasicStringAlloc, ASCII> >, std::__1::allocator<std::__1::tuple<unsigned int, String::BasicT<String::BasicStringAlloc, ASCII> > > > m_UnitNameParts;  // offset 0xe0
};
}
#endif // XP2 scaffold
