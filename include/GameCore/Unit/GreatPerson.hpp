#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/ParentPtr.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Unit/Movement/PlotEntry.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace Simulation::GreatPeople { struct GreatActivation; }
namespace GameCore::Map::Player::Visibility { struct Instance; }

namespace GameCore::Unit {

class GreatPerson {
public:
    GreatPerson();
    GreatPerson(const GreatPerson&);
    GreatPerson& operator=(GreatPerson&&);
    ~GreatPerson();

    // Bind the live roster unit without resetting its existing grant.
    explicit GreatPerson(Instance& unit);
    // XP2 declaration 0x2c196f0
    void GetPassiveNameText(String::Basic & sText) const;
    // XP2 declaration 0x2c19740
    void GetPassiveEffectText(String::Basic & sText) const;
    void GetActivationPlots(const Simulation::GreatPeople::GreatActivation&,
                            Types::Vector<unsigned, Types::LinearAlloc::Default<1, 0>>&, int range = -1) const;
    void GetActivationPlots(const Simulation::GreatPeople::GreatActivation&,
                            Movement::PlotList&, int range = -1) const;
    // XP2 declaration 0x2c1b150
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    void VisitActivationPlot(const Simulation::GreatPeople::GreatActivation&,
                             const Map::Player::Visibility::Instance&, const Map::IInstance::Plot*,
                             Movement::PlotList&) const;

    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;  // 0x0
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x8
    GameCore::GreatPersonClassTypes m_eClass;  // 0xc
    int m_iActionCharges;  // 0x10
};

} // namespace GameCore::Unit
