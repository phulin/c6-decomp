#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Gossip/Occurrence.hpp"

namespace xp2::GameCore::Game::Gossip {

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b6f40
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b7030
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29b7040
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7120
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7150
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3b00
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c3c20
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c3c30
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c7df0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8010
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x24
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b7280
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b7370
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29b7380
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7460
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7490
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3c70
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c3d10
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c3d20
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8050
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c80e0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x24
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b7820
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b78e0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b79c0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b79f0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3e40
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c3f50
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c3f60
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8280
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c82b0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c84a0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b7ae0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b7ba0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7c80
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7cb0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3f80
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4050
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4060
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c84c0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c84f0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8630
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29be2b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29be370
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29be450
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29be480
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c62b0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c63c0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c63d0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb8e0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb910
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cbb00
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8740
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b8830
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b8910
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b8940
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c43d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c44a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c44b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8b00
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8b30
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8c70
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c3760
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c3850
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c3930
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c3960
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7c30
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7d00
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7d10
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cdbc0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cdbf0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cdd30
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b7da0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b7e80
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7f60
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7f90
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4080
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4190
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c41a0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8650
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8680
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8870
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8080
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b8160
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b8240
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b8270
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c41c0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4260
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4270
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8890
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c88c0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8930
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8d10
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b8db0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b8e90
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b8ec0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c45d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c46a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c46b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8e20
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8e50
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8f90
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8fa0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b9080
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b9160
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b9190
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c46d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c47a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c47b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8fb0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8fe0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c9120
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bdcf0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bddd0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bdeb0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bdee0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6070
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6140
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6150
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb510
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb540
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb680
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bab30
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bac20
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bad00
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bad30
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4f70
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5040
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5050
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9bf0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9c20
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c9d60
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b9850
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b9920
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b9a00
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b9a30
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c49d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4aa0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4ab0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9450
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9480
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c95d0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b9270
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b9370
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b9450
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b9480
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c47d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c48a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c48b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9140
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9170
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c92b0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b9b10
    virtual void SendGossipToAi(GameCore::Player::Instance & viewer) const;
    // XP2 declaration 0x29b9b60
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b9da0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b9dd0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4ad0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4b70
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4b80
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c95f0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9620
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c9690
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bbbd0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bbc90
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bbd70
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bbda0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5510
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c55e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c55f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca390
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca3c0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ca500
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bb920
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bb9f0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bbad0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bbb00
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5410
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c54e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c54f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca200
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca230
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ca370
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b7560
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b7630
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29b7640
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b7720
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b7750
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c3d40
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c3e10
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c3e20
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8100
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8260
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bc190
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bc290
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bc370
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bc3a0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5720
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5830
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5840
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca6b0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca6e0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ca8d0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b9550
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b9620
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29b9630
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b9710
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b9740
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c48d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c49a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c49b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c92d0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9430
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29ba1e0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29ba2b0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ba2c0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29ba3a0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29ba3d0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4ca0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4d70
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4d80
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9840
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c99a0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29ba4b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29ba580
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ba590
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29ba670
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29ba6a0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4da0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4e70
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4e80
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c99c0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9b20
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29ba770
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29ba840
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ba850
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29ba930
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29ba960
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4ea0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4f40
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4f50
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9b40
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9bd0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bb3a0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bb470
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29bb480
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bb560
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bb590
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5240
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c52e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c52f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9fc0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca050
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bae00
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29baed0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29baee0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bafc0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29baff0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5070
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5140
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5150
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9d80
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9ef0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bb0d0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bb1a0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29bb1b0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bb290
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bb2c0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5170
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5210
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5220
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c9f10
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c9fa0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29be830
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29be900
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29be910
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29be9f0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bea20
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c64c0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6560
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6570
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cbbe0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cbc70
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c1b40
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c1c10
    virtual void SendGossipToAi(GameCore::Player::Instance & viewer) const;
    // XP2 declaration 0x29c1cb0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c1d90
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c1dc0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7210
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c72e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c72f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ccbd0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ccd30
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c1ea0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c1f70
    virtual void SendGossipToAi(GameCore::Player::Instance & viewer) const;
    // XP2 declaration 0x29c20b0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c20e0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7310
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c73e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c73f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ccd50
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ccd80
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ccec0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c3460
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c3560
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c3640
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c3670
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7af0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7c00
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7c10
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd980
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd9b0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cdba0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bd340
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bd400
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bd4e0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bd510
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5d60
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5e30
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5e40
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb050
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb080
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb1c0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b9f40
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29ba000
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29ba0e0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29ba110
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4ba0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4c70
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4c80
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c96b0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c96e0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c9820
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bb660
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bb730
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bb810
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bb840
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5310
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c53e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c53f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca070
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca0a0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ca1e0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bca30
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bcaf0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bcbd0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bcc00
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5a90
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5b60
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5b70
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cac40
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cac70
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cade0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29be540
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29be650
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29be730
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29be760
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c63f0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6490
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c64a0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cbb20
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cbb50
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cbbc0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bc460
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bc520
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bc600
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bc630
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5860
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5930
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5940
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca8f0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca920
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29caa60
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bd050
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bd170
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bd250
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bd280
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5c60
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5d30
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5d40
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29caec0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29caef0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb030
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29beb90
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bec50
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bed30
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bed60
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6590
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6660
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6670
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cbc90
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cbcc0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cbe00
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8390
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b84a0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b8580
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b85b0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c4290
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c4370
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c4380
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8950
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8990
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8ad0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bc710
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bc840
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bc920
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bc950
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5960
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5a40
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5a50
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29caa80
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29caab0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cac10
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bd9f0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bdb00
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bdbe0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bdc10
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5f60
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6040
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6050
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb380
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb3b0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb4f0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bdff0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29be0c0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29be1a0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29be1d0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6170
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6280
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6290
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb6a0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb6d0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb8c0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bf4b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bf580
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bf660
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bf690
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c68c0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6990
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c69a0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc1f0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc220
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc360
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bee80
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bef50
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bf030
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bf060
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6690
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6760
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6770
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cbe20
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cbe50
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cbfa0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bf1b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bf2a0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bf380
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bf3b0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6790
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6870
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6880
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cbfc0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc000
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc080
    ~OccurrenceInstance();
    // XP2 declaration 0x29cc1c0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::DataType"> data;  // 0x18
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x30
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bf7a0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bf920
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bfa00
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bfa30
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c69c0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6a90
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6aa0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc380
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc3b0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc4f0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bfb40
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bfc40
    virtual void SendGossipToAi(GameCore::Player::Instance & viewer) const;
    // XP2 declaration 0x29bfd30
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bfd60
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6ac0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6b60
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6b70
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc510
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc540
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc5b0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bfe70
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bfff0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c00d0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c0100
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6b90
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6c30
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6c40
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc5d0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc600
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc670
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c0210
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c0390
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c0470
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c04a0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6c60
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6d00
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6d10
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc690
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc6c0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc730
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c05b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c0730
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c0810
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c0840
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6d30
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6dd0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6de0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc750
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc780
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc7f0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c0950
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c0ad0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c0bb0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c0be0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6e00
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6ea0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6eb0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc810
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc840
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc8b0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c0cf0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c0e70
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c0f50
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c0f80
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6ed0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c6f70
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c6f80
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc8d0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc900
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cc970
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c1090
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c1210
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c12f0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c1320
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c6fa0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7040
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7050
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cc990
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cc9c0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cca30
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c1430
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c15b0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c1690
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c16c0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7070
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7110
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7120
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cca50
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cca80
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ccaf0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c17d0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c1950
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c1a30
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c1a60
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7140
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c71e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c71f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ccb10
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ccb40
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ccbb0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x20
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c28b0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c2a00
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c2ae0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c2b10
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7630
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7740
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7750
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd130
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd160
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd350
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c21f0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c22b0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c2390
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c23c0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7410
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c74e0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c74f0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ccee0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ccf10
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd050
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c2530
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c2670
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c2750
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c2780
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7530
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7600
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7610
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd070
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd0a0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd110
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c31a0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c3270
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c3350
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c3380
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c79f0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7ac0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7ad0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd7f0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd820
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd960
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bd600
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bd7b0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bd890
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bd8c0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5e60
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5f30
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5f40
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cb1e0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cb210
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cb360
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x24
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29b8a50
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29b8b30
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29b8c10
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b8c40
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c44d0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c45a0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c45b0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29c8c90
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c8cc0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29c8e00
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bbed0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bbfa0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bc080
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bc0b0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5620
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c56f0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5700
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29ca520
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29ca550
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29ca690
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29bcd30
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29bce00
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29bcee0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29bcf10
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c5b90
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c5c30
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c5c40
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cae00
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cae30
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29caea0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x1c
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c2bf0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c2ca0
    virtual void SendGossipToAi(GameCore::Player::Instance & viewer) const;
    // XP2 declaration 0x29c2db0
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c2de0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c7770
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c7880
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c7890
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd370
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd3a0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd590
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

template<> class OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE">> : public GameCore::Game::Gossip::Occurrence {
public:
    // XP2 declaration 0x29c2ed0
    // DWARF: virtual bool GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const;
    virtual bool GetDescription(xp2::Type<"Localization::String"> & szGossip, const GameCore::Player::Instance & kViewedPlayer, xp2::Type<"Localization::String"> & szCivInfo) const;
    // XP2 declaration 0x29c2fa0
    virtual void SendGossipToAi(GameCore::Player::Instance & p) const;
    // XP2 declaration 0x29c3080
    virtual void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29c30b0
    virtual void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29c78b0
    // DWARF: static GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE> * Create(GameCore::PlayerTypes ePlayer);
    static OccurrenceInstance<xp2::Type<"GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE">> * Create(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29c79c0
    static GameCore::GossipTypes GetInstanceType();
    // XP2 declaration 0x29c79d0
    static GameCore::Game::Gossip::Occurrence * CreateBase();
    // XP2 declaration 0x29cd5b0
    OccurrenceInstance(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29cd5e0
    virtual GameCore::PlayerTypes GetOtherPlayer() const;
    // XP2 declaration 0x29cd7d0
    OccurrenceInstance();
private:
    xp2::Type<"GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::DataType"> data;  // 0x14
    GameCore::PlayerTypes m_eOtherPlayer;  // 0x18
};

} // namespace xp2::GameCore::Game::Gossip
