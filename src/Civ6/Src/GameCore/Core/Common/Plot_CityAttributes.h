#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }

namespace GameCore::Map::Plot {

class ICityAttributes {
protected:
    virtual const GameCore::City::Instance * GetCity(GameCore::Player::CityID) const = 0;
    virtual const GameCore::District::Instance * GetDistrict(GameCore::Player::DistrictID) const = 0;
};

} // namespace GameCore::Map::Plot

namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map { class CityPlots; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Map::Plot {

class CityAttributes : public GameCore::Map::Plot::ICityAttributes {
    friend class GameCore::Cache::Map::Plot::Instance;
    friend class GameCore::Map::CityPlots;
protected:
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kValues;
public:
    // XP2 declaration 0x27bbbf0
    CityAttributes();
    // XP2 declaration 0x27bbc20
    void Initialize();
    // XP2 declaration 0x2bc80f0
    void Update(const GameCore::Map::Plot::Reflection::CityAttributes1 & kValues);
    // XP2 declaration 0x27f8c40
    bool IsValid() const;
    // XP2 declaration 0x2004120
    GameCore::PlayerTypes GetPlayer() const;
    void ClearPlayer();
    // XP2 declaration 0x27c41c0
    void SetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc81b0
    GameCore::DistrictTypes GetDistrictType() const;
    // XP2 declaration 0x21674b0
    GameCore::Player::DistrictID GetDistrict() const;
    // XP2 declaration 0x27c41e0
    void SetDistrict(GameCore::Player::ComponentID::IDType idValue);
    // XP2 declaration 0x2bc8200
    bool IsDistrictComplete() const;
    // XP2 declaration 0x2bc8250
    bool IsDistrictPillaged() const;
    // XP2 declaration 0x2bc82a0
    bool IsInternalOnlyDistrict() const;
    // XP2 declaration 0x1fe25f0
    GameCore::BuildingTypes GetWonderType() const;
    // XP2 declaration 0x2a3e320
    void SetWonderType(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2bc8100
    bool IsWonderComplete() const;
    // XP2 declaration 0x2bc8170
    bool IsCity() const;
    // XP2 declaration 0x2bc8330
    bool IsDomainValid(GameCore::DomainMask eDomainMask) const;
    // XP2 declaration 0x2bc8340
    bool AreAllDomainsValid(GameCore::DomainMask eDomainMask) const;
    // XP2 declaration 0x2bc8350
    bool IsDomainValid(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2bc8390
    void SetDomainValid(GameCore::DomainMask eDomainMask, bool bValid);
    // XP2 declaration 0x2bc83b0
    void SetDomainValid(GameCore::DomainTypes eDomain, bool bValid);
    // XP2 declaration 0x2143460
    GameCore::Player::CityID GetWorkingCity() const;
    // XP2 declaration 0x2d67050
    void SetWorkingCity(GameCore::Player::ComponentID::IDType idValue);
    // XP2 declaration 0x2a42630
    void SetWorkingCity(GameCore::PlayerTypes ePlayer, GameCore::Player::ComponentID::IDType idValue);
    // XP2 declaration 0x2a42640
    void SetWorkingCity(const GameCore::Player::ComponentID & kID);
    void ClearWorkingCity();
    // XP2 declaration 0x1fe2460
    GameCore::Player::CityID GetOwningCity() const;
    void ClearOwningCity();
    void SetOwningCity(GameCore::PlayerTypes, GameCore::Player::ComponentID::IDType);
    // XP2 declaration 0x2bcac40
    void SetOwningCity(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27c41d0
    void SetOwningCity(GameCore::Player::ComponentID::IDType idValue);
    // XP2 declaration 0x2a42610
    uint32 GetPlotYieldEffect() const;
    // XP2 declaration 0x2bc8030
    bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bc8090
    bool Read(::Serialization::IStream & loadFrom, int iVersion);
protected:
    // XP2 declaration 0x2a42620
    void SetPlotYieldEffect(uint32 uiPlotYieldEffect);
    // XP2 declaration 0x2bc8370
    GameCore::DomainMask GetDomainMask(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2bc8310
    virtual const GameCore::City::Instance * GetCity(GameCore::Player::CityID kID) const;
    // XP2 declaration 0x2bc8320
    virtual const GameCore::District::Instance * GetDistrict(GameCore::Player::DistrictID kID) const;
};

// Linux XP2 RVA 0x2a42630
inline void CityAttributes::SetWorkingCity(GameCore::PlayerTypes ePlayer, GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idWorkingCity = static_cast<GameCore::Player::ComponentID::IDType>(idValue);
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {
inline bool Plot::CityAttributes::IsValid() const {
    return m_kValues.m_ePlayer != -1;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetPlayer(GameCore::PlayerTypes ePlayer) {
    m_kValues.m_ePlayer = static_cast<PackedPlayerType>(ePlayer);
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetDistrict(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idDistrict = idValue;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetOwningCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idOwningCity = idValue;
}
}
namespace GameCore::Map {
inline uint32 Plot::CityAttributes::GetPlotYieldEffect() const {
    return m_kValues.m_uiPlotYieldEffect;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetPlotYieldEffect(uint32 uiPlotYieldEffect) {
    m_kValues.m_uiPlotYieldEffect = uiPlotYieldEffect;
}
}
namespace GameCore::Map {
inline void Plot::CityAttributes::SetWonderType(GameCore::BuildingTypes eBuilding) {
    m_kValues.m_eWonderType = static_cast<PackedBuildingType>(eBuilding);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::CityID CityAttributes::GetOwningCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idOwningCity);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::CityID CityAttributes::GetWorkingCity() const {
    return GameCore::Player::CityID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idWorkingCity);
}
}
namespace GameCore::Map::Plot {
inline GameCore::Player::DistrictID CityAttributes::GetDistrict() const {
    return GameCore::Player::DistrictID(static_cast<PlayerTypes>(m_kValues.m_ePlayer), m_kValues.m_idDistrict);
}
}
namespace GameCore::Map::Plot {
inline void CityAttributes::SetOwningCity(const GameCore::Player::ComponentID& kID) {
    SetPlayer(kID.GetPlayer());
    m_kValues.m_idOwningCity = kID.GetID();
}
}

namespace GameCore::Map {
inline void Plot::CityAttributes::SetDomainValid(GameCore::DomainTypes eDomain, bool bValid) {
    SetDomainValid(GetDomainMask(eDomain), bValid);
}
}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x27bbbf0
inline CityAttributes::CityAttributes() { Initialize(); }

// Linux XP2 RVA 0x27bbc20
inline void CityAttributes::Initialize() {
    m_kValues.m_ePlayer = -1;
    m_kValues.m_eWonderType = -1;
    m_kValues.m_idDistrict = -1;
    m_kValues.m_idWorkingCity = -1;
    m_kValues.m_idOwningCity = -1;
    m_kValues.m_uiPlotYieldEffect = 0;
    m_kValues.m_validDomains = 0;
}

// Linux XP2 RVA 0x2004120
inline GameCore::PlayerTypes CityAttributes::GetPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_kValues.m_ePlayer);
}

// Linux XP2 RVA 0x1fe25f0
inline BuildingTypes CityAttributes::GetWonderType() const {
    return static_cast<BuildingTypes>(m_kValues.m_eWonderType);
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2d67050
inline void Plot::CityAttributes::SetWorkingCity(GameCore::Player::ComponentID::IDType idValue) {
    m_kValues.m_idWorkingCity = idValue;
}

} // namespace GameCore::Map
