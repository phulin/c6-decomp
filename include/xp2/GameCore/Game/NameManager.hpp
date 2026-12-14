#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class NameManager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x29ff870
    static const GameCore::Game::NameManager & Get();
    // XP2 declaration 0x29ff890
    static GameCore::Game::NameManager & Edit();
    // XP2 declaration 0x29ff8b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29ff930
    static GameCore::Game::NameManager * CreateComponent();
    // XP2 declaration 0x2a00c30
    // DWARF: bool GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GetUnitNamePart(const GameCore::Unit::Instance &, unsigned int uiPart, GameCore::LocalizationString & out, xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a00d20
    unsigned int GetUnitNamePrefix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00da0
    unsigned int GetUnitNameSuffix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00eb0
    // DWARF: bool GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, unsigned int uiUnitNamePrefix, unsigned int uiUnitNameSuffix, GameCore::LocalizationString & out, xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a01040
    // DWARF: bool GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a02570
    // XP2 declaration 0x2a025b0
    virtual ~NameManager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::NameManager>"> m_syncArchive;  // 0x18
    bool m_bSkipContinentSearches;  // 0xb0
    xp2::Type<"FAutoVariable<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >, GameCore::Game::NameManager>"> m_UsedCityNames;  // 0xb8
    xp2::Type<"std::__1::vector<std::__1::tuple<unsigned int, String::BasicT<String::BasicStringAlloc, ASCII> >, std::__1::allocator<std::__1::tuple<unsigned int, String::BasicT<String::BasicStringAlloc, ASCII> > > >"> m_UnitNameParts;  // 0xe0
};

} // namespace xp2::GameCore::Game
