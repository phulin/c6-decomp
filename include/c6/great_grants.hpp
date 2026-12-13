#pragma once

#include "c6/great_people.hpp"
#include "c6/starting_grants.hpp"

namespace c6::unit_lifetime { struct Manager; }
namespace c6::eras { struct GameEras; }

namespace c6::great_people {

struct SpawnCity {
    const City& city;
    const plot_yield::CityState& plots;
};

struct SpawnDistrict {
    const DistrictWork& district;
    const City* city;
    const movement::Plot* plot;
};

struct SpawnLocations {
    std::vector<SpawnCity> cities{};
    std::vector<SpawnDistrict> districts{};
};

// Borrow the shared unit and era managers. City and district lists have
// independent player-manager order. Keep units alive through synchronous signals.
struct GreatGrants {
    using Unit = initialization::StartingUnit;
    initialization::StartingGrants& units;
    const eras::GameEras& eras;
    const plot_yield::Definitions& defs;
    std::span<const ZoningDefinition> zoning{};
    std::array<SpawnLocations, 64> locations{};
    bool obsolete_religion = false; // StartEra lookup
    std::function<void(const Unit&)> report_unit{}; // 0x9c3482f5
    std::function<void(Unit&)> created{}; // Unit creation signal, null city
    std::function<void(Unit&, Int person, Int yield, Int percent)> granted{};
    std::function<void(Int player, movement::Id unit)> manage_person{};
    std::function<void(const Unit&, Int type, Int person)> report_grant{}; // 0x8dfa08b7

    // Direct creation uses this or the registered manager for immediate removal.
    unit_lifetime::Manager* lifetime = nullptr;

    void Set(Unit&, Int person, Int type, Int charges) const;
    void ChangeActionCharges(Unit&, Int delta) const;
    [[nodiscard]] bool HasUsedActionCharges(const Unit&) const;
    [[nodiscard]] bool HasPassiveEffect(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEra(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEraChronologyIndex(const Unit&) const;
};

} // namespace c6::great_people

namespace c6::history {

// Borrow the same unit roster, era state and yield definitions as the grant.
struct OnGreatPersonCreated {
    using Hash = std::uint32_t;
    using Id = std::int32_t;
    const great_people::GreatGrants& grants;
    std::function<void(Hash type, Id actor, PlotCoord location, Hash key, Id value)> handle_moment;

    [[nodiscard]] std::function<void()> SubscribeToSignal() const;
    void HandleSignal(const initialization::StartingUnit*, Id person, Id yield, Id percent) const;
    void UnsubscribeFromSignal(std::function<void()>& handle) const;
};

} // namespace c6::history

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::GreatPerson
namespace GameCore::Unit {
class GreatPerson {
public:
    // XP2 declaration 0x242a2c0
    GreatPerson(const GameCore::Unit::GreatPerson &);
    // XP2 declaration 0x242a300
    ~GreatPerson();
    // XP2 declaration 0x2c3bf40
    GameCore::Unit::GreatPerson & operator=(GameCore::Unit::GreatPerson &&);
    // XP2 declaration 0x2c19550
    GreatPerson();
    // XP2 declaration 0x2c196f0
    void GetPassiveNameText(String::Basic & sText) const;
    // XP2 declaration 0x2c19740
    void GetPassiveEffectText(String::Basic & sText) const;
    // XP2 declaration 0x2c1abf0
    void GetActivationPlots(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & plotIndices, int range) const;
    // XP2 declaration 0x2c1acb0
    void GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const;
    // XP2 declaration 0x2c1b150
    AutoVariableString toString() const;
private:
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;  // offset 0x0
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // offset 0x8
    GameCore::GreatPersonClassTypes m_eClass;  // offset 0xc
    int m_iActionCharges;  // offset 0x10
};
}
#endif // XP2 scaffold
