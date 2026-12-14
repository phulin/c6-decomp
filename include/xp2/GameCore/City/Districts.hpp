#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Districts {
public:
    // XP2 declaration 0x2429840
    unsigned int size() const;
    // XP2 declaration 0x2884c70
    Districts();
    // XP2 declaration 0x2884cb0
    ~Districts();
    // XP2 declaration 0x2885490
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28864a0
    // DWARF: const GameCore::District::Instance * GetNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const;
    const GameCore::District::Instance * GetNext(xp2::Type<"GameCore::City::Districts::MatchNextFunction"> kFunc, unsigned int uiWantIndex) const;
    // XP2 declaration 0x2886660
    const GameCore::District::Instance * GetNext(GameCore::DistrictTypes eDistrictType, unsigned int uiWantIndex) const;
    // XP2 declaration 0x28868f0
    GameCore::District::Instance * EditNext(GameCore::DistrictTypes eDistrictType, unsigned int uiWantIndex);
    // XP2 declaration 0x28869f0
    // DWARF: GameCore::City::Districts::MatchNextFunction GetMatchContaminated() const;
    xp2::Type<"GameCore::City::Districts::MatchNextFunction"> GetMatchContaminated() const;
    // XP2 declaration 0x2886a20
    // DWARF: GameCore::City::Districts::MatchNextFunction GetMatchOccupiedByEnemy() const;
    xp2::Type<"GameCore::City::Districts::MatchNextFunction"> GetMatchOccupiedByEnemy() const;
    // XP2 declaration 0x28b0180
    GameCore::City::Districts & operator=(GameCore::City::Districts && other);
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    xp2::Type<"GameCore::City::Districts::DistrictIDList"> m_kDistricts;  // 0x8
    int m_iExtraDistricts;  // 0x20
};

} // namespace xp2::GameCore::City
