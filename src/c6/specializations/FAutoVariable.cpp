// XP2 FAutoVariable
// Original specialization sites, retained for comparison with the shared template.

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::edit()
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x243b3d0
// plot_yield::PropertyMap& PlayerPropertyStream::Edit() const {
//     if (player.dirty_properties) player.dirty_properties->insert(&player.properties);
//     return player.properties;
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::load(Serialization::IStream&)
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b491d0
// void PlayerPropertyStream::Load(std::istream& in) const {
//     message_stream::ReadProperties(in, player.properties, names);
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::loadDelta(Serialization::IStream&)
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b491e0
// void PlayerPropertyStream::LoadDelta(std::istream& in) const {
//     Load(in);
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::dummyLoadDelta(Serialization::IStream&)
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b491f0
// void PlayerPropertyStream::DummyLoadDelta(std::istream& in) const {
//     plot_yield::PropertyMap discard;
//     message_stream::ReadProperties(in, discard);
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::save(Serialization::OStream&) const
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b49240
// void PlayerPropertyStream::Save(std::ostream& out) const {
//     message_stream::WriteProperties(out, player.properties, message_stream::PropertyKeys::hashes);
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::saveDelta(Serialization::OStream&) const
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b49250
// void PlayerPropertyStream::SaveDelta(std::ostream& out) const {
//     Save(out);
// }

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::clearDelta()
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b49260
// void PlayerPropertyStream::ClearDelta() const {}

// FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>::reset()
// src/c6/initialization/player_property_stream.cpp
// // Linux XP2 RVA 0x2b49a00
// void PlayerPropertyStream::Reset() const {
//     player.properties.clear();
// }

// FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>::load(Serialization::IStream&)
// src/c6/city_stream.cpp
// // Linux XP2 RVA 0x28b0ce0
// void CityStream::LoadCitizens(In& in, CityCitizens& citizens) const {
//     Read(in, citizens);
// }

// FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>::dummyLoadDelta(Serialization::IStream&)
// src/c6/city_stream.cpp
// // Linux XP2 RVA 0x28b0d00
// void CityStream::DiscardCitizensDelta(In& in) const {
//     CityCitizens temporary;
//     temporary.Construct(yields.size());
//     Read(in, temporary);
// }

// FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>::reset()
// src/c6/growth.cpp
// // Linux XP2 RVA 0x28b14e0
// void CityCitizens::ResetVariable(std::size_t yield_count) {
//     CityCitizens fresh;
//     fresh.Construct(yield_count);
//     *this = fresh;
// }

// FAutoVariable<GameCore::City::Culture, GameCore::City::Instance>::reset()
// src/c6/city_turn.cpp
// // Linux XP2 RVA 0x28b09d0
// void CityCulture::Reset() { *this = Construct(); }

// FAutoVariable<GameCore::City::Gold, GameCore::City::Instance>::reset()
// src/c6/purchase.cpp
// // Linux XP2 RVA 0x28acce0
// void CityGold::Reset(GoldResetScalars tail) {
//     auto temporary = Construct();
//     // XP2 copies all 16 bytes even though Gold() only constructs the parent
//     // and vectors. Model the four values without reading uninitialized memory.
//     temporary.plot_cost_modifier = tail.plot_cost_modifier;
//     temporary.siphoned_gold = tail.siphoned_gold;
//     temporary.purchase_districts = tail.purchase_districts;
//     temporary.gold_per_citizen = tail.gold_per_citizen;
//     *this = temporary;
// }

// FAutoVariable<GameCore::Random, GameCore::Game::Instance>::edit()
// src/c6/game.cpp
// // Linux XP2 RVA 0x1fe7230
// Random& SyncRandomVariable::edit() noexcept {
//     if (changed) *changed = true;
//     return value;
// }
