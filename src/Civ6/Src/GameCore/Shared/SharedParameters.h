#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::SharedParameters {

enum ParameterTypes { PARAM_TYPE = 192784602, PARAM_FLAGS = -967143770, PARAM_MODIFIERS = -1749939689, PARAM_DIRECTIVE = 2105759047, PARAM_X0 = 1400339205, PARAM_Y0 = 1248610884, PARAM_X1 = 611339155, PARAM_Y1 = 1030453970, PARAM_UNIT0_PLAYER = -689016953, PARAM_UNIT0_ID = 1133126720, PARAM_UNIT1_PLAYER = 440692505, PARAM_UNIT1_ID = -80329947, PARAM_CITY0_PLAYER = 1072684823, PARAM_CITY0_ID = 2065823638, PARAM_CITY1_PLAYER = -213524599, PARAM_CITY1_ID = -1013083917, PARAM_RESOURCE0_TYPE = -153243594, PARAM_IMPROVEMENT0_TYPE = -875860043, PARAM_PROMOTION0_TYPE = 486998853, PARAM_DISTRICT0_TYPE = 1914727735, PARAM_ROUTE0_TYPE = 658064137, PARAM_WMD0_TYPE = -603361542, PARAM_TARGET0_LOCATION = 775855212, PARAM_SOURCE0_LOCATION = 1913945486, PARAM_TURN = -1484526924, PARAM_X = 1400339205, PARAM_Y = 1248610884, PARAM_UNIT_PLAYER = -689016953, PARAM_UNIT_ID = 1133126720, PARAM_CITY_PLAYER = 1072684823, PARAM_CITY_ID = 2065823638, PARAM_RESOURCE_TYPE = -153243594, PARAM_IMPROVEMENT_TYPE = -875860043, PARAM_PROMOTION_TYPE = 486998853, PARAM_DISTRICT_TYPE = 1914727735, PARAM_ROUTE_TYPE = 658064137, PARAM_WMD_TYPE = -603361542, PARAM_TARGET_LOCATION = 775855212, PARAM_SOURCE_LOCATION = 1913945486, };

} // namespace GameCore::SharedParameters

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::SharedParameters {

struct Instance {
    uint uiModifiers;
    // XP2 declaration 0x2d51cb0
    Instance();
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance();
    // XP2 declaration 0x2d9c430
    uint GetModifiers() const;
    // XP2 declaration 0x21a3950
    void SetModifiers(uint uiValue);
    virtual bool Read(::Serialization::IStream &) = 0;
    virtual bool Write(::Serialization::OStream &) const = 0;
    virtual bool Read(const ::Data::TypedVariantMap &) = 0;
    // XP2 declaration 0x28199e0
    virtual bool Write(::Data::TypedVariantMap & kParameters) const;
    // XP2 declaration 0x2d51fe0
    virtual AutoVariableString toString() const;
};

} // namespace GameCore::SharedParameters

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::SharedParameters {

struct Location0 {
protected:
    GameCore::PlotCoord kLocation0;
public:
    // XP2 declaration 0x2705c50
    GameCore::PlotCoord AsLocation() const;
    // XP2 declaration 0x281fc00
    GameCore::PlotCoord AsLocation0() const;
    // XP2 declaration 0x281acb0
    void SetAsLocation(const GameCore::PlotCoord & kLocation) noexcept;
    // XP2 declaration 0x2d9c9c0
    void SetAsLocation(int iX, int iY);
    // XP2 declaration 0x2da10a0
    void SetAsLocation0(const GameCore::PlotCoord & kLocation);
    void SetAsLocation0(int, int);
    void SetX0(int);
    void SetY0(int);
};

struct Location1 {
protected:
    GameCore::PlotCoord kLocation1;
public:
    // XP2 declaration 0x281fc10
    GameCore::PlotCoord AsLocation1() const;
    // XP2 declaration 0x2da10b0
    void SetAsLocation1(const GameCore::PlotCoord & kLocation);
    void SetAsLocation1(int, int);
    void SetX1(int);
    void SetY1(int);
};

} // namespace GameCore::SharedParameters

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::SharedParameters {

struct Unit0 {
protected:
    GameCore::Player::UnitID kUnit0;
public:
    // XP2 declaration 0x2d81820
    GameCore::Player::UnitID AsUnitID() const;
    // XP2 declaration 0x2d819a0
    void SetAsUnitID(const GameCore::Player::UnitID & kID);
    // XP2 declaration 0x2d819b0
    void SetAsUnitID(GameCore::PlayerTypes ePlayer, uint id);
};

} // namespace GameCore::SharedParameters

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::SharedParameters {

struct SingleLocation : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
    // XP2 declaration 0x2d51d20
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d51ce0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d51d60
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2d51df0
    virtual AutoVariableString toString() const;
    // XP2 declaration 0x2d51d80
    static bool Read(const ::Data::TypedVariantMap & kParameters, uint uiXKey, uint uiYKey, GameCore::PlotCoord * pOut);
};

} // namespace GameCore::SharedParameters

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class UnitID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::SharedParameters {

struct SingleUnit : public GameCore::SharedParameters::Unit0, public GameCore::SharedParameters::Instance {
    // XP2 declaration 0x2d51e90
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d51e50
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d51fb0
    virtual bool Read(const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2d51f40
    virtual AutoVariableString toString() const;
    // XP2 declaration 0x2d51ed0
    static bool Read(const ::Data::TypedVariantMap & kParameters, uint uiPlayerKey, uint uiIDKey, GameCore::Player::UnitID * pkOut);
};

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters { struct Instance; }

namespace GameCore::SharedParameters {

using InstanceRef = std::shared_ptr<GameCore::SharedParameters::Instance>;

// Linux XP2 RVA 0x2d9c430
inline uint Instance::GetModifiers() const { return uiModifiers; }

} // namespace GameCore::SharedParameters

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::SharedParameters {
inline AutoVariableString Instance::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u", uiModifiers);
    return result;
}
}

// Linux XP2 RVA 0x21a3950
inline void GameCore::SharedParameters::Instance::SetModifiers(uint uiValue) {
    this->uiModifiers = uiValue;
}

namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location0::AsLocation() const {
    return kLocation0;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation(const GameCore::PlotCoord & kLocation) noexcept {
    kLocation0 = kLocation;
}
}
namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location0::AsLocation0() const {
    return kLocation0;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation(int iX, int iY) {
    kLocation0.x = iX;
    kLocation0.y = iY;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation0(const GameCore::PlotCoord & kLocation) {
    kLocation0 = kLocation;
}
}

namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location1::AsLocation1() const {
    return kLocation1;
}
}
namespace GameCore::SharedParameters {
inline void Location1::SetAsLocation1(const GameCore::PlotCoord& kLocation) {
    kLocation1 = kLocation;
}
}

namespace GameCore::SharedParameters {
inline Player::UnitID Unit0::AsUnitID() const {
    return kUnit0;
}
}
namespace GameCore::SharedParameters {
inline void Unit0::SetAsUnitID(const Player::UnitID& kID) {
    kUnit0 = kID;
}
}
namespace GameCore::SharedParameters {
inline void Unit0::SetAsUnitID(PlayerTypes ePlayer, uint id) {
    kUnit0.SetPlayer(ePlayer);
    kUnit0.SetID(id);
}
}

#include "CivTech/Libs/DataVariant/Data_Variant.h"
namespace GameCore::SharedParameters {
inline bool SingleUnit::Read(const ::Data::TypedVariantMap & kParameters, uint uiPlayerKey,
                      uint uiIDKey, GameCore::Player::UnitID * pkOut) {
    const ::Data::TypedVariant * pkPlayer = kParameters.FindVariant(uiPlayerKey);
    const ::Data::TypedVariant * pkID = kParameters.FindVariant(uiIDKey);
    if (pkPlayer && pkID) {
        pkOut->SetPlayer(static_cast<GameCore::PlayerTypes>(pkPlayer->GetValue().m_iValue));
        pkOut->SetID(pkID->GetValue().m_uiValue);
    } else {
        pkOut->Reset();
    }
    return true;
}
}
