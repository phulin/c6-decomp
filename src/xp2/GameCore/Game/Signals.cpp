#include "xp2/GameCore/Game/Signals.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2695140
Signals::~Signals() {
    /* XP2 assembly
    0x2695140: push   rbx
    0x2695141: mov    rbx,rdi
    0x2695144: lea    rdi,[rbx+0x19c8]
    0x269514b: call   1e56890 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695150: lea    rdi,[rbx+0x19b0]
    0x2695157: call   1e56890 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269515c: lea    rdi,[rbx+0x1998]
    0x2695163: call   1f54eb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695168: lea    rdi,[rbx+0x1980]
    0x269516f: call   1f54eb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695174: lea    rdi,[rbx+0x1968]
    0x269517b: call   1efe000 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695180: lea    rdi,[rbx+0x1950]
    0x2695187: call   1e6a630 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269518c: lea    rdi,[rbx+0x1938]
    0x2695193: call   1e6a630 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695198: lea    rdi,[rbx+0x1920]
    0x269519f: call   1eec7c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951a4: lea    rdi,[rbx+0x1908]
    0x26951ab: call   1e734c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951b0: lea    rdi,[rbx+0x18f0]
    0x26951b7: call   1fa12d0 <GameCore::Message::SignalBase::ProtoSignal<void (bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951bc: lea    rdi,[rbx+0x18d8]
    0x26951c3: call   1f99c10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Configuration::MapSourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951c8: lea    rdi,[rbx+0x18c0]
    0x26951cf: call   1e20df0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951d4: lea    rdi,[rbx+0x18a8]
    0x26951db: call   1e20df0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Game::Component::VisualStateSequence, bool&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951e0: lea    rdi,[rbx+0x1890]
    0x26951e7: call   1ea7d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951ec: lea    rdi,[rbx+0x1878]
    0x26951f3: call   1ea7d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26951f8: lea    rdi,[rbx+0x1860]
    0x26951ff: call   1ee2550 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695204: lea    rdi,[rbx+0x1848]
    0x269520b: call   1f62760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695210: lea    rdi,[rbx+0x1830]
    0x2695217: call   1f62760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269521c: lea    rdi,[rbx+0x1818]
    0x2695223: call   1f62760 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695228: lea    rdi,[rbx+0x1800]
    0x269522f: call   1e1cc60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695234: lea    rdi,[rbx+0x17e8]
    0x269523b: call   1f66580 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695240: lea    rdi,[rbx+0x17d0]
    0x2695247: call   1ece250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269524c: lea    rdi,[rbx+0x17b8]
    0x2695253: call   1ece250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695258: lea    rdi,[rbx+0x17a0]
    0x269525f: call   1ece250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695264: lea    rdi,[rbx+0x1788]
    0x269526b: call   1eab220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695270: lea    rdi,[rbx+0x1770]
    0x2695277: call   1f0a800 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269527c: lea    rdi,[rbx+0x1758]
    0x2695283: call   1fad180 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695288: lea    rdi,[rbx+0x1740]
    0x269528f: call   1e430b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695294: lea    rdi,[rbx+0x1728]
    0x269529b: call   1eaa520 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952a0: lea    rdi,[rbx+0x1710]
    0x26952a7: call   1ec1510 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952ac: lea    rdi,[rbx+0x16f8]
    0x26952b3: call   1edb7d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952b8: lea    rdi,[rbx+0x16e0]
    0x26952bf: call   1f53140 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952c4: lea    rdi,[rbx+0x16c8]
    0x26952cb: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952d0: lea    rdi,[rbx+0x16b0]
    0x26952d7: call   1e991c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952dc: lea    rdi,[rbx+0x1698]
    0x26952e3: call   1e991c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952e8: lea    rdi,[rbx+0x1680]
    0x26952ef: call   1e991c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26952f4: lea    rdi,[rbx+0x1668]
    0x26952fb: call   1f4c0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695300: lea    rdi,[rbx+0x1650]
    0x2695307: call   1f4c0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269530c: lea    rdi,[rbx+0x1638]
    0x2695313: call   1f4c0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695318: lea    rdi,[rbx+0x1620]
    0x269531f: call   1f46b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695324: lea    rdi,[rbx+0x1608]
    0x269532b: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695330: lea    rdi,[rbx+0x15f0]
    0x2695337: call   1ee2740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269533c: lea    rdi,[rbx+0x15d8]
    0x2695343: call   1ecf0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695348: lea    rdi,[rbx+0x15c0]
    0x269534f: call   1fa1840 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695354: lea    rdi,[rbx+0x15a8]
    0x269535b: call   1eb6030 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Map::Plot::Instance const*, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695360: lea    rdi,[rbx+0x1590]
    0x2695367: call   1e15060 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269536c: lea    rdi,[rbx+0x1578]
    0x2695373: call   1f37d50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695378: lea    rdi,[rbx+0x1560]
    0x269537f: call   1f37d50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695384: lea    rdi,[rbx+0x1548]
    0x269538b: call   1e50770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695390: lea    rdi,[rbx+0x1530]
    0x2695397: call   1fb7310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269539c: lea    rdi,[rbx+0x1518]
    0x26953a3: call   1eb1d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953a8: lea    rdi,[rbx+0x1500]
    0x26953af: call   1e1fa00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953b4: lea    rdi,[rbx+0x14e8]
    0x26953bb: call   1e4dbb0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GoodyHutTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953c0: lea    rdi,[rbx+0x14d0]
    0x26953c7: call   1e15060 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953cc: lea    rdi,[rbx+0x14b8]
    0x26953d3: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953d8: lea    rdi,[rbx+0x14a0]
    0x26953df: call   1fb7310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953e4: lea    rdi,[rbx+0x1488]
    0x26953eb: call   1e06210 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953f0: lea    rdi,[rbx+0x1470]
    0x26953f7: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26953fc: lea    rdi,[rbx+0x1458]
    0x2695403: call   1ee9b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695408: lea    rdi,[rbx+0x1440]
    0x269540f: call   1ee9b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695414: lea    rdi,[rbx+0x1428]
    0x269541b: call   1ee9b70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695420: lea    rdi,[rbx+0x1410]
    0x2695427: call   1f26050 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269542c: lea    rdi,[rbx+0x13f8]
    0x2695433: call   1f26050 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695438: lea    rdi,[rbx+0x13e0]
    0x269543f: call   1fb34c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695444: lea    rdi,[rbx+0x13c8]
    0x269544b: call   1efd910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695450: lea    rdi,[rbx+0x13b0]
    0x2695457: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269545c: lea    rdi,[rbx+0x1398]
    0x2695463: call   1ed5400 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695468: lea    rdi,[rbx+0x1380]
    0x269546f: call   1e2a6a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695474: lea    rdi,[rbx+0x1368]
    0x269547b: call   1eeb9d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695480: lea    rdi,[rbx+0x1350]
    0x2695487: call   1f646f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::Player::CityID, GameCore::Player::CityID, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269548c: lea    rdi,[rbx+0x1338]
    0x2695493: call   1e2a6a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695498: lea    rdi,[rbx+0x1320]
    0x269549f: call   1f07e00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954a4: lea    rdi,[rbx+0x1308]
    0x26954ab: call   1fa8970 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954b0: lea    rdi,[rbx+0x12f0]
    0x26954b7: call   1fa8970 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954bc: lea    rdi,[rbx+0x12d8]
    0x26954c3: call   1ea7d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954c8: lea    rdi,[rbx+0x12c0]
    0x26954cf: call   1f61440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954d4: lea    rdi,[rbx+0x12a8]
    0x26954db: call   1f795c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954e0: lea    rdi,[rbx+0x1290]
    0x26954e7: call   1f61440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954ec: lea    rdi,[rbx+0x1278]
    0x26954f3: call   1e77cf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord const&, GameCore::RouteTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26954f8: lea    rdi,[rbx+0x1260]
    0x26954ff: call   1f77830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695504: lea    rdi,[rbx+0x1248]
    0x269550b: call   1f8c830 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695510: lea    rdi,[rbx+0x1230]
    0x2695517: call   1ec1050 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269551c: lea    rdi,[rbx+0x1218]
    0x2695523: call   1e47390 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695528: lea    rdi,[rbx+0x1200]
    0x269552f: call   1e83280 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695534: lea    rdi,[rbx+0x11e8]
    0x269553b: call   1f7a6d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ProjectTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695540: lea    rdi,[rbx+0x11d0]
    0x2695547: call   1f77700 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269554c: lea    rdi,[rbx+0x11b8]
    0x2695553: call   1f77700 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695558: lea    rdi,[rbx+0x11a0]
    0x269555f: call   1f77700 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::PolicyTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695564: lea    rdi,[rbx+0x1188]
    0x269556b: call   1e21f70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695570: lea    rdi,[rbx+0x1170]
    0x2695577: call   1e21f70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269557c: lea    rdi,[rbx+0x1158]
    0x2695583: call   1edff70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695588: lea    rdi,[rbx+0x1140]
    0x269558f: call   1e57870 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695594: lea    rdi,[rbx+0x1128]
    0x269559b: call   1f02ab0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955a0: lea    rdi,[rbx+0x1110]
    0x26955a7: call   1e987b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955ac: lea    rdi,[rbx+0x10f8]
    0x26955b3: call   1e07ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance*, GameCore::Player::CityID), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955b8: lea    rdi,[rbx+0x10e0]
    0x26955bf: call   1f1c050 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::City::Instance*, GameCore::Map::Plot::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955c4: lea    rdi,[rbx+0x10c8]
    0x26955cb: call   1e9c160 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955d0: lea    rdi,[rbx+0x10b0]
    0x26955d7: call   1e349e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955dc: lea    rdi,[rbx+0x1098]
    0x26955e3: call   1f12d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955e8: lea    rdi,[rbx+0x1080]
    0x26955ef: call   1e0a4b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes, char const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26955f4: lea    rdi,[rbx+0x1068]
    0x26955fb: call   1e53f60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695600: lea    rdi,[rbx+0x1050]
    0x2695607: call   1e32860 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269560c: lea    rdi,[rbx+0x1038]
    0x2695613: call   1e32860 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::PromiseTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695618: lea    rdi,[rbx+0x1020]
    0x269561f: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695624: lea    rdi,[rbx+0x1008]
    0x269562b: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695630: lea    rdi,[rbx+0xff0]
    0x2695637: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269563c: lea    rdi,[rbx+0xfd8]
    0x2695643: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695648: lea    rdi,[rbx+0xfc0]
    0x269564f: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695654: lea    rdi,[rbx+0xfa8]
    0x269565b: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695660: lea    rdi,[rbx+0xf90]
    0x2695667: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269566c: lea    rdi,[rbx+0xf78]
    0x2695673: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695678: lea    rdi,[rbx+0xf60]
    0x269567f: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695684: lea    rdi,[rbx+0xf48]
    0x269568b: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695690: lea    rdi,[rbx+0xf30]
    0x2695697: call   1f57700 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269569c: lea    rdi,[rbx+0xf18]
    0x26956a3: call   1ebd150 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlotCoord const&, GameCore::WMDTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956a8: lea    rdi,[rbx+0xf00]
    0x26956af: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956b4: lea    rdi,[rbx+0xee8]
    0x26956bb: call   1ef6ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956c0: lea    rdi,[rbx+0xed0]
    0x26956c7: call   1e464f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956cc: lea    rdi,[rbx+0xeb8]
    0x26956d3: call   1e464f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956d8: lea    rdi,[rbx+0xea0]
    0x26956df: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956e4: lea    rdi,[rbx+0xe88]
    0x26956eb: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956f0: lea    rdi,[rbx+0xe70]
    0x26956f7: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26956fc: lea    rdi,[rbx+0xe58]
    0x2695703: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695708: lea    rdi,[rbx+0xe40]
    0x269570f: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695714: lea    rdi,[rbx+0xe28]
    0x269571b: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695720: lea    rdi,[rbx+0xe10]
    0x2695727: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269572c: lea    rdi,[rbx+0xdf8]
    0x2695733: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695738: lea    rdi,[rbx+0xde0]
    0x269573f: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695744: lea    rdi,[rbx+0xdc8]
    0x269574b: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695750: lea    rdi,[rbx+0xdb0]
    0x2695757: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269575c: lea    rdi,[rbx+0xd98]
    0x2695763: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695768: lea    rdi,[rbx+0xd80]
    0x269576f: call   1f0b440 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance&, GameCore::Player::Instance&, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695774: lea    rdi,[rbx+0xd68]
    0x269577b: call   1f889c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695780: lea    rdi,[rbx+0xd50]
    0x2695787: call   1f889c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269578c: lea    rdi,[rbx+0xd38]
    0x2695793: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695798: lea    rdi,[rbx+0xd20]
    0x269579f: call   1ebb0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957a4: lea    rdi,[rbx+0xd08]
    0x26957ab: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957b0: lea    rdi,[rbx+0xcf0]
    0x26957b7: call   1f33ad0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957bc: lea    rdi,[rbx+0xcd8]
    0x26957c3: call   1ebb0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957c8: lea    rdi,[rbx+0xcc0]
    0x26957cf: call   1e29dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957d4: lea    rdi,[rbx+0xca8]
    0x26957db: call   1eacf70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957e0: lea    rdi,[rbx+0xc90]
    0x26957e7: call   1e49300 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*, int, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957ec: lea    rdi,[rbx+0xc78]
    0x26957f3: call   1ebb0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26957f8: lea    rdi,[rbx+0xc60]
    0x26957ff: call   1eb2b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695804: lea    rdi,[rbx+0xc48]
    0x269580b: call   1fa9740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695810: lea    rdi,[rbx+0xc30]
    0x2695817: call   1fa9090 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes, GameCore::Game::PlayerRandomDamageArray const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269581c: lea    rdi,[rbx+0xc18]
    0x2695823: call   1f2d8b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::DefeatTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695828: lea    rdi,[rbx+0xc00]
    0x269582f: call   1fa6280 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::TeamTypes, GameCore::VictoryTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695834: lea    rdi,[rbx+0xbe8]
    0x269583b: call   1f881a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695840: lea    rdi,[rbx+0xbd0]
    0x2695847: call   1f31670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269584c: lea    rdi,[rbx+0xbb8]
    0x2695853: call   1ec4da0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695858: lea    rdi,[rbx+0xba0]
    0x269585f: call   1e156c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695864: lea    rdi,[rbx+0xb88]
    0x269586b: call   1ec4da0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695870: lea    rdi,[rbx+0xb70]
    0x2695877: call   1e519d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269587c: lea    rdi,[rbx+0xb58]
    0x2695883: call   1e519d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695888: lea    rdi,[rbx+0xb40]
    0x269588f: call   1e519d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695894: lea    rdi,[rbx+0xb28]
    0x269589b: call   1e519d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958a0: lea    rdi,[rbx+0xb10]
    0x26958a7: call   1e519d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958ac: lea    rdi,[rbx+0xaf8]
    0x26958b3: call   1ee5110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958b8: lea    rdi,[rbx+0xae0]
    0x26958bf: call   1ee5110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958c4: lea    rdi,[rbx+0xac8]
    0x26958cb: call   1ee5110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958d0: lea    rdi,[rbx+0xab0]
    0x26958d7: call   1ee5110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958dc: lea    rdi,[rbx+0xa98]
    0x26958e3: call   1ee5110 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958e8: lea    rdi,[rbx+0xa80]
    0x26958ef: call   1f5c650 <GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26958f4: lea    rdi,[rbx+0xa68]
    0x26958fb: call   1e7e110 <GameCore::Message::SignalBase::ProtoSignal<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695900: lea    rdi,[rbx+0xa50]
    0x2695907: call   1e115b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269590c: lea    rdi,[rbx+0xa38]
    0x2695913: call   1e115b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CommemorationTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695918: lea    rdi,[rbx+0xa20]
    0x269591f: call   1e608c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695924: lea    rdi,[rbx+0xa08]
    0x269592b: call   1e608c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695930: lea    rdi,[rbx+0x9f0]
    0x2695937: call   1ec9d10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269593c: lea    rdi,[rbx+0x9d8]
    0x2695943: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695948: lea    rdi,[rbx+0x9c0]
    0x269594f: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695954: lea    rdi,[rbx+0x9a8]
    0x269595b: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695960: lea    rdi,[rbx+0x990]
    0x2695967: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269596c: lea    rdi,[rbx+0x978]
    0x2695973: call   1e72de0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695978: lea    rdi,[rbx+0x960]
    0x269597f: call   1ea8520 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695984: lea    rdi,[rbx+0x948]
    0x269598b: call   1e5d660 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695990: lea    rdi,[rbx+0x930]
    0x2695997: call   1f70d30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::PlayerIntroductionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x269599c: lea    rdi,[rbx+0x918]
    0x26959a3: call   1e9da00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959a8: lea    rdi,[rbx+0x900]
    0x26959af: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959b4: lea    rdi,[rbx+0x8e8]
    0x26959bb: call   1f23780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959c0: lea    rdi,[rbx+0x8d0]
    0x26959c7: call   1f5a0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959cc: lea    rdi,[rbx+0x8b8]
    0x26959d3: call   1fad180 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959d8: lea    rdi,[rbx+0x8a0]
    0x26959df: call   1e50850 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959e4: lea    rdi,[rbx+0x888]
    0x26959eb: call   1e50850 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959f0: lea    rdi,[rbx+0x870]
    0x26959f7: call   1fad180 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x26959fc: lea    rdi,[rbx+0x858]
    0x2695a03: call   1f1d7e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::ImprovementTypes, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a08: lea    rdi,[rbx+0x840]
    0x2695a0f: call   1f433e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a14: lea    rdi,[rbx+0x828]
    0x2695a1b: call   1e33780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a20: lea    rdi,[rbx+0x810]
    0x2695a27: call   1e33780 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a2c: lea    rdi,[rbx+0x7f8]
    0x2695a33: call   1e7ee10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::ImprovementInitializationParameters const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a38: lea    rdi,[rbx+0x7e0]
    0x2695a3f: call   1f908a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, GameCore::ResourceTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a44: lea    rdi,[rbx+0x7c8]
    0x2695a4b: call   1e51250 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a50: lea    rdi,[rbx+0x7b0]
    0x2695a57: call   1e88f70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a5c: lea    rdi,[rbx+0x798]
    0x2695a63: call   1f67990 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a68: lea    rdi,[rbx+0x780]
    0x2695a6f: call   1f11040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a74: lea    rdi,[rbx+0x768]
    0x2695a7b: call   1f11040 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::GovernmentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a80: lea    rdi,[rbx+0x750]
    0x2695a87: call   1e2e270 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a8c: lea    rdi,[rbx+0x738]
    0x2695a93: call   1e2e270 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695a98: lea    rdi,[rbx+0x720]
    0x2695a9f: call   1f88870 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695aa4: lea    rdi,[rbx+0x708]
    0x2695aab: call   1e2e270 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ab0: lea    rdi,[rbx+0x6f0]
    0x2695ab7: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695abc: lea    rdi,[rbx+0x6d8]
    0x2695ac3: call   1f27e60 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ac8: lea    rdi,[rbx+0x6c0]
    0x2695acf: call   1e3ea10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ad4: lea    rdi,[rbx+0x6a8]
    0x2695adb: call   1e7a4e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ae0: lea    rdi,[rbx+0x690]
    0x2695ae7: call   1e95c00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695aec: lea    rdi,[rbx+0x678]
    0x2695af3: call   1e6f5a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695af8: lea    rdi,[rbx+0x660]
    0x2695aff: call   1e78b00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b04: lea    rdi,[rbx+0x648]
    0x2695b0b: call   1f92dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b10: lea    rdi,[rbx+0x630]
    0x2695b17: call   1f92dd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b1c: lea    rdi,[rbx+0x618]
    0x2695b23: call   1ebfba0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b28: lea    rdi,[rbx+0x600]
    0x2695b2f: call   1fb1b60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, FixedPointT<8u>), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b34: lea    rdi,[rbx+0x5e8]
    0x2695b3b: call   1e2d8b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b40: lea    rdi,[rbx+0x5d0]
    0x2695b47: call   1e3d170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b4c: lea    rdi,[rbx+0x5b8]
    0x2695b53: call   1e3d170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b58: lea    rdi,[rbx+0x5a0]
    0x2695b5f: call   1e2cc80 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b64: lea    rdi,[rbx+0x588]
    0x2695b6b: call   1e75100 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b70: lea    rdi,[rbx+0x570]
    0x2695b77: call   1e6d940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b7c: lea    rdi,[rbx+0x558]
    0x2695b83: call   1e6d940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b88: lea    rdi,[rbx+0x540]
    0x2695b8f: call   1e6d940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695b94: lea    rdi,[rbx+0x528]
    0x2695b9b: call   1efcbd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::District::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ba0: lea    rdi,[rbx+0x510]
    0x2695ba7: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bac: lea    rdi,[rbx+0x4f8]
    0x2695bb3: call   1f57980 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bb8: lea    rdi,[rbx+0x4e0]
    0x2695bbf: call   1e3cf50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, GameCore::Player::Instance&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bc4: lea    rdi,[rbx+0x4c8]
    0x2695bcb: call   1e85150 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Combat::Results const&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bd0: lea    rdi,[rbx+0x4b0]
    0x2695bd7: call   1f261b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bdc: lea    rdi,[rbx+0x498]
    0x2695be3: call   1f261b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695be8: lea    rdi,[rbx+0x480]
    0x2695bef: call   1ecb640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695bf4: lea    rdi,[rbx+0x468]
    0x2695bfb: call   1e69680 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c00: lea    rdi,[rbx+0x450]
    0x2695c07: call   1eea2e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c0c: lea    rdi,[rbx+0x438]
    0x2695c13: call   1f6e0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c18: lea    rdi,[rbx+0x420]
    0x2695c1f: call   1e0a640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BeliefTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c24: lea    rdi,[rbx+0x408]
    0x2695c2b: call   1ef7bd0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c30: lea    rdi,[rbx+0x3f0]
    0x2695c37: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c3c: lea    rdi,[rbx+0x3d8]
    0x2695c43: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c48: lea    rdi,[rbx+0x3c0]
    0x2695c4f: call   1e0ee40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c54: lea    rdi,[rbx+0x3a8]
    0x2695c5b: call   1e0ef00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c60: lea    rdi,[rbx+0x390]
    0x2695c67: call   1f194b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c6c: lea    rdi,[rbx+0x378]
    0x2695c73: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c78: lea    rdi,[rbx+0x360]
    0x2695c7f: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c84: lea    rdi,[rbx+0x348]
    0x2695c8b: call   1ecb640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c90: lea    rdi,[rbx+0x330]
    0x2695c97: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695c9c: lea    rdi,[rbx+0x318]
    0x2695ca3: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ca8: lea    rdi,[rbx+0x300]
    0x2695caf: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695cb4: lea    rdi,[rbx+0x2e8]
    0x2695cbb: call   1ecb640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695cc0: lea    rdi,[rbx+0x2d0]
    0x2695cc7: call   1e27480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ccc: lea    rdi,[rbx+0x2b8]
    0x2695cd3: call   1ee9d40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695cd8: lea    rdi,[rbx+0x2a0]
    0x2695cdf: call   1f6bf90 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ContinentTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695ce4: lea    rdi,[rbx+0x288]
    0x2695ceb: call   1f7c6f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695cf0: lea    rdi,[rbx+0x270]
    0x2695cf7: call   1ecb640 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695cfc: lea    rdi,[rbx+0x258]
    0x2695d03: call   1fb7310 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d08: lea    rdi,[rbx+0x240]
    0x2695d0f: call   1ec1510 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d14: lea    rdi,[rbx+0x228]
    0x2695d1b: call   1f2de10 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d20: lea    rdi,[rbx+0x210]
    0x2695d27: call   1f17170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d2c: lea    rdi,[rbx+0x1f8]
    0x2695d33: call   1f17170 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d38: lea    rdi,[rbx+0x1e0]
    0x2695d3f: call   1e84ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d44: lea    rdi,[rbx+0x1c8]
    0x2695d4b: call   1e84ea0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d50: lea    rdi,[rbx+0x1b0]
    0x2695d57: call   1f2be30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d5c: lea    rdi,[rbx+0x198]
    0x2695d63: call   1e08bf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::Unit::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d68: lea    rdi,[rbx+0x180]
    0x2695d6f: call   1ee6a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d74: lea    rdi,[rbx+0x168]
    0x2695d7b: call   1ee6a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d80: lea    rdi,[rbx+0x150]
    0x2695d87: call   1e62b40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d8c: lea    rdi,[rbx+0x138]
    0x2695d93: call   1ee6a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695d98: lea    rdi,[rbx+0x120]
    0x2695d9f: call   1e63c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695da4: lea    rdi,[rbx+0x108]
    0x2695dab: call   1f4fa50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::UnitTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695db0: lea    rdi,[rbx+0xf0]
    0x2695db7: call   1ee6a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695dbc: lea    rdi,[rbx+0xd8]
    0x2695dc3: call   1e6bd00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695dc8: lea    rdi,[rbx+0xc0]
    0x2695dcf: call   1ed83d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695dd4: lea    rdi,[rbx+0xa8]
    0x2695ddb: call   1e4b0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695de0: lea    rdi,[rbx+0x90]
    0x2695de7: call   1e4b0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695dec: lea    rdi,[rbx+0x78]
    0x2695df0: call   1e4b0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695df5: lea    rdi,[rbx+0x60]
    0x2695df9: call   1e4b0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695dfe: lea    rdi,[rbx+0x48]
    0x2695e02: call   1ebeb20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695e07: lea    rdi,[rbx+0x30]
    0x2695e0b: call   1ebeb20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Barbarian::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695e10: lea    rdi,[rbx+0x18]
    0x2695e14: call   1e5bef0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2695e19: mov    rdi,rbx
    0x2695e1c: pop    rbx
    0x2695e1d: jmp    1e4cd30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    */
    xp2::unimplemented(0x2695140);
}

} // namespace xp2::GameCore::Game
