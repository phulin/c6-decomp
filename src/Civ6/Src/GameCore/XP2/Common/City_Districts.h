#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class Districts; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City { class Districts; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Districts &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Districts &);
}

namespace GameCore::City {

class Districts {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Districts &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Districts &);
    using DistrictIDList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;
    using MatchNextFunction = std::function<bool (const GameCore::District::Instance *)>;
protected:
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::City::Districts::DistrictIDList m_kDistricts;
    int m_iExtraDistricts;
public:
    // XP2 declaration 0x2884c70
    Districts();
    // XP2 declaration 0x2884cb0
    ~Districts();
    Districts(GameCore::City::Districts &&);
    // XP2 declaration 0x28b0180
    GameCore::City::Districts & operator=(GameCore::City::Districts && other);
    // XP2 declaration 0x2884d90
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2884c20
    void InitializeLists();
    // XP2 declaration 0x2886de0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x2886e90
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2884dd0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2884c30
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2884e10
    GameCore::District::Instance * Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion);
    // XP2 declaration 0x2884ee0
    GameCore::District::Instance * Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion);
    // XP2 declaration 0x28850e0
    void RemoveDistrict(GameCore::DistrictTypes eDistrictType);
    // XP2 declaration 0x2885100
    void RemoveDistrict(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2884f30
    void Destroy(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2884cf0
    void DestroyAll();
    // XP2 declaration 0x28852c0
    GameCore::District::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x285fa70
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Begin() const;
    // XP2 declaration 0x285fa80
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator End() const;
    // XP2 declaration 0x200dd00
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x200dd10
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x2429840
    uint size() const;
    // XP2 declaration 0x1fe56c0
    const GameCore::City::Districts::DistrictIDList & GetList() const;
    // XP2 declaration 0x28854e0
    int GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty, bool bNotPillaged) const;
    // XP2 declaration 0x2885670
    int GetNumDistrictsOfType(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x2885620
    int GetNumAllowedDistricts() const;
    // XP2 declaration 0x285fd20
    int GetExtraDistricts() const;
    // XP2 declaration 0x24200d0
    void ChangeExtraDistricts(int iDelta);
    // XP2 declaration 0x2885790
    bool HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const;
    // XP2 declaration 0x2885870
    bool IsComplete(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2885930
    bool IsComplete(const GameCore::District::Instance * pkDistrict) const;
    // XP2 declaration 0x2885940
    bool IsPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2885980
    bool IsPillaged(const GameCore::District::Instance * pkDistrict) const;
    // XP2 declaration 0x2885990
    bool AreAllPillaged(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2885a70
    bool AreAnyPillaged(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2885b20
    void SetPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation, bool bPillaged, GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType);
    // XP2 declaration 0x2885c00
    void SetPillaged(GameCore::District::Instance * pkDistrict, bool bPillaged, GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType);
    // XP2 declaration 0x2885f70
    bool IsContaminated(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2886000
    bool IsContaminated(const GameCore::District::Instance * pkDistrict) const;
    // XP2 declaration 0x2886040
    bool IsOccupiedByEnemy(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x28860b0
    bool IsOccupiedByEnemy(const GameCore::District::Instance * pkDistrict) const;
    // XP2 declaration 0x28869c0
    GameCore::City::Districts::MatchNextFunction GetMatchPillaged() const;
    // XP2 declaration 0x28869f0
    GameCore::City::Districts::MatchNextFunction GetMatchContaminated() const;
    // XP2 declaration 0x2886a20
    GameCore::City::Districts::MatchNextFunction GetMatchOccupiedByEnemy() const;
    // XP2 declaration 0x2886660
    const GameCore::District::Instance * GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const;
    // XP2 declaration 0x28864a0
    const GameCore::District::Instance * GetNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const;
    // XP2 declaration 0x2886570
    const GameCore::District::Instance * GetNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const;
    // XP2 declaration 0x28868f0
    GameCore::District::Instance * EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex);
    // XP2 declaration 0x2886730
    GameCore::District::Instance * EditNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex);
    // XP2 declaration 0x2886800
    GameCore::District::Instance * EditNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex);
    // XP2 declaration 0x2886100
    bool HasPrereqDistrict(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2886110
    bool HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const;
    // XP2 declaration 0x28861c0
    bool HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x28861f0
    bool HasDistrictOfMilitaryDomain(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x28862a0
    const GameCore::District::Instance * GetDistrictAt(int iPlotIndex) const;
    // XP2 declaration 0x28858b0
    const GameCore::District::Instance * GetDistrictAt(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2886330
    GameCore::District::Instance * EditDistrictAt(int iPlotIndex);
    // XP2 declaration 0x2885b80
    GameCore::District::Instance * EditDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28852f0
    const GameCore::District::Instance * GetDistrict(GameCore::DistrictTypes eDistrictType, bool bAllowReplacements) const;
    // XP2 declaration 0x2885230
    GameCore::District::Instance * EditDistrict(GameCore::DistrictTypes eDistrictType);
    // XP2 declaration 0x28863c0
    const GameCore::District::Instance * GetDistrictByID(GameCore::Player::ComponentID::IDType id) const;
    // XP2 declaration 0x28863e0
    GameCore::District::Instance * EditDistrictByID(GameCore::Player::ComponentID::IDType id);
    // XP2 declaration 0x2886400
    const GameCore::District::Instance * GetDistrictByIndex(uint uiIndex) const;
    // XP2 declaration 0x2886450
    GameCore::District::Instance * EditDistrictByIndex(uint uiIndex);
    // XP2 declaration 0x28853c0
    int GetPrereqDistrictPlotID(GameCore::DistrictTypes eDistrictType) const;
    // XP2 declaration 0x2885490
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x28852e0
    const GameCore::Player::Districts & GetOwnerDistricts() const;
    // XP2 declaration 0x2884ed0
    GameCore::Player::Districts & EditOwnerDistricts();
};

// Linux XP2 RVA 0x1fe56c0
inline const GameCore::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::City

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace GameCore::City {
inline uint Districts::size() const {
    return m_kDistricts.size();
}
}
namespace GameCore::City {
inline int Districts::GetExtraDistricts() const {
    return m_iExtraDistricts;
}
}
namespace GameCore::City {
inline void Districts::ChangeExtraDistricts(int iDelta) {
    m_iExtraDistricts += iDelta;
}
}

namespace GameCore::City {
inline const GameCore::City::Instance & Districts::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline GameCore::City::Instance & Districts::EditCity() {
    return *m_pCity;
}
}
namespace GameCore::City {
inline Districts& Districts::operator=(Districts&& other) {
    m_pCity = other.m_pCity;
    m_kDistricts.operator=(std::move(other.m_kDistricts));
    m_iExtraDistricts = other.m_iExtraDistricts;
    return *this;
}
}

namespace GameCore::City {
inline GameCore::District::Instance * Districts::Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    return Create(PlotCoord(iX, iY), eDistrictType, bComplete, bOriginalCompletion);
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x285fa70
inline Districts::DistrictIDList::const_iterator Districts::Begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x285fa80
inline Districts::DistrictIDList::const_iterator Districts::End() const {
    return m_kDistricts.end();
}

// Linux XP2 RVA 0x200dd00
inline Districts::DistrictIDList::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x200dd10
inline Districts::DistrictIDList::const_iterator Districts::end() const {
    return m_kDistricts.end();
}

} // namespace GameCore::City
