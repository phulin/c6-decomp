#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/Trade.hpp"
#include "Data/typed_variant.hpp"

namespace GameCore::Cache::City::EventStream {

enum class Command : int { INVALID, CREATE, DESTROY, UPDATE };

// Implicit special members.
// Linux XP2 RVA 0x2717e00 0x2719130
class Entry {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x2717fb0
    class CityAi {
    public:
        CityAi();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::AI::CityBuild::Values m_kValues;  // 0x8
    };

    // Implicit special members.
    // Linux XP2 RVA 0x2718000
    class Common {
    public:
        Common();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Instance::Values m_kValues;  // 0x8
    };

    // Implicit special members.
    // Linux XP2 RVA 0x2717fd0
    class CulturalIdentity {
    public:
        CulturalIdentity();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::CulturalIdentity::Values m_kValues;  // 0x8
    };

    class Culture {
    public:
        Culture();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Culture::Values m_kValues;  // 0x4
    };

    class Districts {
    public:
        Districts();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Districts::Values m_kValues;  // 0x4
    };

    class Gold {
    public:
        Gold();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Gold::Values m_kValues;  // 0x4
    };

    class Growth {
    public:
        Growth();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Growth::Values m_kValues;  // 0x4
    };

    // Implicit special members.
    // Linux XP2 RVA 0x2717fc0
    class Power {
    public:
        Power();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Power::Values m_kValues;  // 0x8
    };

    // Implicit special members.
    // Linux XP2 RVA 0x2717ff0
    class Religion {
    public:
        Religion();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Religion::Values m_kValues;  // 0x8
    };

    // Implicit special members.
    // Linux XP2 RVA 0x2717fe0
    class Trade {
    public:
        Trade();
        Command m_eCommand = Command::INVALID;  // 0x0
        GameCore::Cache::City::Trade::Values m_kValues;  // 0x8
    };

    Common m_kCommon;  // 0x0
    Growth m_kGrowth;  // 0xa0
    Culture m_kCulture;  // 0x140
    Gold m_kGold;  // 0x15c
    Religion m_kReligion;  // 0x168
    Districts m_kDistricts;  // 0x1c8
    Trade m_kTrade;  // 0x1d8
    CulturalIdentity m_kCulturalIdentity;  // 0x2a0
    Power m_kPower;  // 0x388
    CityAi m_kCityAi;  // 0x420
    ::Data::TypedVariantMap m_kProperties;  // 0x4d8
};

} // namespace GameCore::Cache::City::EventStream
