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

class Entry {
public:
    class CityAi {
    public:
        // XP2 declaration 0x2717fa0
        CityAi();
        // XP2 declaration 0x2717fb0
        ~CityAi();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::AI::CityBuild::Values m_kValues;  // 0x8
    };

    class Common {
    public:
        // XP2 declaration 0x2717f10
        Common();
        // XP2 declaration 0x2718000
        ~Common();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Instance::Values m_kValues;  // 0x8
    };

    class CulturalIdentity {
    public:
        // XP2 declaration 0x2717f80
        CulturalIdentity();
        // XP2 declaration 0x2717fd0
        ~CulturalIdentity();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::CulturalIdentity::Values m_kValues;  // 0x8
    };

    class Culture {
    public:
        // XP2 declaration 0x2717f30
        Culture();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Culture::Values m_kValues;  // 0x4
    };

    class Districts {
    public:
        // XP2 declaration 0x2717f60
        Districts();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Districts::Values m_kValues;  // 0x4
    };

    class Gold {
    public:
        // XP2 declaration 0x2717f40
        Gold();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Gold::Values m_kValues;  // 0x4
    };

    class Growth {
    public:
        // XP2 declaration 0x2717f20
        Growth();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Growth::Values m_kValues;  // 0x4
    };

    class Power {
    public:
        // XP2 declaration 0x2717f90
        Power();
        // XP2 declaration 0x2717fc0
        ~Power();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Power::Values m_kValues;  // 0x8
    };

    class Religion {
    public:
        // XP2 declaration 0x2717f50
        Religion();
        // XP2 declaration 0x2717ff0
        ~Religion();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Religion::Values m_kValues;  // 0x8
    };

    class Trade {
    public:
        // XP2 declaration 0x2717f70
        Trade();
        // XP2 declaration 0x2717fe0
        ~Trade();
    private:
        GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
        GameCore::Cache::City::Trade::Values m_kValues;  // 0x8
    };

    // XP2 declaration 0x2717e00
    Entry();
    // XP2 declaration 0x2719130
    ~Entry();
private:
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
