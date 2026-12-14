#pragma once

#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"

namespace GameCore::Cache::City::EventStream {

class Entry {
public:
    class CityAi;
    class Common;
    class CulturalIdentity;
    class Culture;
    class Districts;
    class Gold;
    class Growth;
    class Power;
    class Religion;
    class Trade;
    // XP2 declaration 0x2717e00
    Entry();
    // XP2 declaration 0x2719130
    ~Entry();
private:
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Common"> m_kCommon;  // 0x0
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Growth"> m_kGrowth;  // 0xa0
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Culture"> m_kCulture;  // 0x140
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Gold"> m_kGold;  // 0x15c
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Religion"> m_kReligion;  // 0x168
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Districts"> m_kDistricts;  // 0x1c8
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Trade"> m_kTrade;  // 0x1d8
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::CulturalIdentity"> m_kCulturalIdentity;  // 0x2a0
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::Power"> m_kPower;  // 0x388
    xp2::Type<"GameCore::Cache::City::EventStream::Entry::CityAi"> m_kCityAi;  // 0x420
    ::Data::TypedVariantMap m_kProperties;  // 0x4d8
};

class Entry::CityAi {
public:
    // XP2 declaration 0x2717fa0
    CityAi();
    // XP2 declaration 0x2717fb0
    ~CityAi();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::AI::CityBuild::Values"> m_kValues;  // 0x8
};

class Entry::Common {
public:
    // XP2 declaration 0x2717f10
    Common();
    // XP2 declaration 0x2718000
    ~Common();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Instance::Values"> m_kValues;  // 0x8
};

class Entry::CulturalIdentity {
public:
    // XP2 declaration 0x2717f80
    CulturalIdentity();
    // XP2 declaration 0x2717fd0
    ~CulturalIdentity();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::CulturalIdentity::Values"> m_kValues;  // 0x8
};

class Entry::Culture {
public:
    // XP2 declaration 0x2717f30
    Culture();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Culture::Values"> m_kValues;  // 0x4
};

class Entry::Districts {
public:
    // XP2 declaration 0x2717f60
    Districts();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Districts::Values"> m_kValues;  // 0x4
};

class Entry::Gold {
public:
    // XP2 declaration 0x2717f40
    Gold();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Gold::Values"> m_kValues;  // 0x4
};

class Entry::Growth {
public:
    // XP2 declaration 0x2717f20
    Growth();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Growth::Values"> m_kValues;  // 0x4
};

class Entry::Power {
public:
    // XP2 declaration 0x2717f90
    Power();
    // XP2 declaration 0x2717fc0
    ~Power();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Power::Values"> m_kValues;  // 0x8
};

class Entry::Religion {
public:
    // XP2 declaration 0x2717f50
    Religion();
    // XP2 declaration 0x2717ff0
    ~Religion();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Religion::Values"> m_kValues;  // 0x8
};

class Entry::Trade {
public:
    // XP2 declaration 0x2717f70
    Trade();
    // XP2 declaration 0x2717fe0
    ~Trade();
private:
    GameCore::Cache::City::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::Cache::City::Trade::Values"> m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City::EventStream
