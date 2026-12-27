#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game { class NationalParks; }
namespace GameCore::City { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/Component/VisualStateSequence.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/ParkData.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Game { class NationalParks; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::NationalParks &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::NationalParks &);
}

namespace GameCore::Game {

class NationalParks : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::NationalParks &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::NationalParks &);
    friend class GameCore::Cache::Game::NationalParks;
    using PlotArray = eastl::vector<int, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_NATIONAL_PARKS = 3109588664;
    FAutoArchiveClassContainer<GameCore::Game::NationalParks> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::ParkData, eastl::allocator>, GameCore::Game::NationalParks> m_kParks;
public:
    // XP2 declaration 0x2a04bb0
    static const GameCore::Game::NationalParks & Get();
    // XP2 declaration 0x2a04bd0
    static GameCore::Game::NationalParks & Edit();
    // XP2 declaration 0x2a04bf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a04c70
    static GameCore::Game::NationalParks * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a04ce0
    NationalParks();
    // XP2 declaration 0x2a04de0
    // XP2 declaration 0x2a04e10
    virtual ~NationalParks() = default;
    NationalParks(const GameCore::Game::NationalParks &);
    GameCore::Game::NationalParks & operator=(const GameCore::Game::NationalParks &);
    // XP2 declaration 0x2a04e30
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a04e50
    virtual void Uninitialize();
    // XP2 declaration 0x2a04e70
    virtual void Reset();
    // XP2 declaration 0x2a04e90
    virtual void DoTurn();
    // XP2 declaration 0x2a04ea0
    void DesignatePark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kBaseTile);
    // XP2 declaration 0x2a05350
    void RemoveParks(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2a057e0
    void RemovePark(int iPlot);
    // XP2 declaration 0x2a05c20
    GameCore::Game::NationalParks::PlotArray GetPossibleParks(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a06230
    GameCore::Game::NationalParks::PlotArray GetPossibleParkTiles(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a06410
    bool IsNationalPark(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a06820
    Localization::String GetNationalParkName(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a06880
    int GetParkTourismForCity(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2a06a30
    void RecordTourismFromParks(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a06b10
    void ComputeParkAmenitiesForPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a06030
    bool IsValidParkTile(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a06440
    const GameCore::Map::Plot::Instance * GetAssociatedBaseTile(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a07090
    int GetTourismFromParkAt(int plotIndex) const;
    // XP2 declaration 0x2a07260
    void GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, ::Types::Vector<GameCore::City::Instance *, ::Types::LinearAlloc::Default<1, 0> > & cities) const;
    // XP2 declaration 0x2a067b0
    uint GetCount() const;
    // XP2 declaration 0x2a067c0
    const GameCore::Game::ParkData * GetAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2a067f0
    const GameCore::Game::ParkData * GetAtLocation(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a06730
    const GameCore::Game::ParkData * FindParkID(GameCore::NationalParkID kID) const;
    // XP2 declaration 0x2a06ff0
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2a07040
    bool RestoreVisibility();
private:
    // XP2 declaration 0x2a051f0
    bool RestoreVisualState(const GameCore::Game::ParkData * pkPark);
    // XP2 declaration 0x2a06e60
    bool RestoreVisibility(const GameCore::Game::ParkData * pkPark);
    // XP2 declaration 0x2a06990
    int GetTourismFromPark(const GameCore::Game::ParkData & kPark) const;
    // XP2 declaration 0x2a06cc0
    void ApplyNationalParkAmenityToNearbyCities(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity);
    // XP2 declaration 0x2a060d0
    bool HasPassableTile(int iBasePlotIndex) const;
    // XP2 declaration 0x2a06670
    const GameCore::Game::ParkData * FindPark(GameCore::PlotCoord kLocation) const;
};

} // namespace GameCore::Game
