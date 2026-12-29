#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class NameManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::NameManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::NameManager &);
}

namespace GameCore::Game {

class NameManager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::NameManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::NameManager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::NameManager> m_syncArchive;
    bool m_bSkipContinentSearches;
    FAutoVariable<::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::NameManager> m_UsedCityNames;
    std::vector<std::tuple<unsigned int, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> >, std::allocator<std::tuple<unsigned int, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > > > m_UnitNameParts;
public:
    // XP2 declaration 0x29ff870
    static const GameCore::Game::NameManager & Get();
    // XP2 declaration 0x29ff890
    static GameCore::Game::NameManager & Edit();
    // XP2 declaration 0x29ff8b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29ff930
    static GameCore::Game::NameManager * CreateComponent();
    // XP2 declaration 0x29ff9a0
    NameManager();
    // XP2 declaration 0x29ffad0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29ffca0
    virtual void Uninitialize();
    // XP2 declaration 0x29ffd10
    virtual void Reset();
    // XP2 declaration 0x29ffd40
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
    // XP2 declaration 0x2a00150
    void MarkCityNamedAsUsed(const GameCore::LocalizationString & cityName);
    // XP2 declaration 0x2a00aa0
    void MarkCityNamedAsUnused(const GameCore::LocalizationString & cityName);
protected:
    // XP2 declaration 0x29ffe40
    bool GenerateCityName(const char * szCivilization, const char * szLeader, const char * szContinent, bool isCapital, int32_t randomDepth, GameCore::LocalizationString & cityName);
    // XP2 declaration 0x29fff70
    bool FindCapitalCityName(::Database::IDatabaseConnection1 * db, bool isCapital, const char * szCivilization, const char * szLeader, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00190
    void GetPossibleCityNames(::Database::IDatabaseConnection1 * db, const char * szCivilization, const char * szLeader, const char * szContinent, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & collection);
    // XP2 declaration 0x2a00570
    bool GetFirstUnusedCivilizationCityName(::Database::IDatabaseConnection1 * db, const char * szContinent, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00560
    bool CanUseUnusedCivilizationCityNames() const;
    // XP2 declaration 0x2a00460
    void RemoveDuplicates(::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & names) const;
    // XP2 declaration 0x2a004b0
    void RemoveCityNamesInUse(::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & names) const;
    // XP2 declaration 0x2a00980
    bool CityNameWasUsed(const GameCore::LocalizationString & cityName) const;
    // XP2 declaration 0x2a00500
    bool PickWeightedRandomName(::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & collection, int32_t maxRandomDepth, GameCore::LocalizationString & name);
    // XP2 declaration 0x2a00b40
    bool PickWeightedRandomName(const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & collection, GameCore::LocalizationString & name);
};

} // namespace GameCore::Game
