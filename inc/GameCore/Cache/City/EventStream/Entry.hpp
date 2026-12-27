#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/City/EventStream/Command.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/Trade.hpp"

namespace GameCore::Cache::City::EventStream {

class Entry {
    class Common;
    class Growth;
    class CityAi;
    class Culture;
    class Gold;
    class Religion;
    class Districts;
    class Trade;
    class CulturalIdentity;
    class Power;
    class Common {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Instance::Values m_kValues;
        // XP2 declaration 0x2717f10
        Common();
    };
    class Growth {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Growth::Values m_kValues;
        // XP2 declaration 0x2717f20
        Growth();
    };
    class CityAi {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::AI::CityBuild::Values m_kValues;
        // XP2 declaration 0x2717fa0
        CityAi();
    };
    class Culture {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Culture::Values m_kValues;
        // XP2 declaration 0x2717f30
        Culture();
    };
    class Gold {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Gold::Values m_kValues;
        // XP2 declaration 0x2717f40
        Gold();
    };
    class Religion {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Religion::Values m_kValues;
        // XP2 declaration 0x2717f50
        Religion();
    };
    class Districts {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Districts::Values m_kValues;
        // XP2 declaration 0x2717f60
        Districts();
    };
    class Trade {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Trade::Values m_kValues;
        // XP2 declaration 0x2717f70
        Trade();
    };
    class CulturalIdentity {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::CulturalIdentity::Values m_kValues;
        // XP2 declaration 0x2717f80
        CulturalIdentity();
    };
    class Power {
    public:
        GameCore::Cache::City::EventStream::Command m_eCommand;
        GameCore::Cache::City::Power::Values m_kValues;
        // XP2 declaration 0x2717f90
        Power();
    };
public:
    GameCore::Cache::City::EventStream::Entry::Common m_kCommon;
    GameCore::Cache::City::EventStream::Entry::Growth m_kGrowth;
    GameCore::Cache::City::EventStream::Entry::Culture m_kCulture;
    GameCore::Cache::City::EventStream::Entry::Gold m_kGold;
    GameCore::Cache::City::EventStream::Entry::Religion m_kReligion;
    GameCore::Cache::City::EventStream::Entry::Districts m_kDistricts;
    GameCore::Cache::City::EventStream::Entry::Trade m_kTrade;
    GameCore::Cache::City::EventStream::Entry::CulturalIdentity m_kCulturalIdentity;
    GameCore::Cache::City::EventStream::Entry::Power m_kPower;
    GameCore::Cache::City::EventStream::Entry::CityAi m_kCityAi;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::City::EventStream
