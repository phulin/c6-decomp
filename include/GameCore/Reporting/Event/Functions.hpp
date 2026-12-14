#pragma once

#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "FixedPointT.hpp"

namespace Localization { class String; }

namespace GameCore::Reporting::Event {

void BeginBlock(unsigned event);
void EndBlock(unsigned event);
bool IsInBlock(unsigned event);
bool Enable(bool enabled);
bool IsEnabled();
bool IsSuspended();
void AddID(const Player::ComponentID& id, Data::TypedVariantMap& map);
void AddIDs(const Player::ComponentID& first, const Player::ComponentID& second, Data::TypedVariantMap& map);
void AddLocation(const Simulation::PlotCoord& plot, unsigned key, Data::TypedVariantMap& map);
void AddLocation(const Simulation::PlotCoord& plot, Data::TypedVariantMap& map);

int Send(Type type);
int Send(Type type, const Player::ComponentID& id);
int Send(Type type, const Player::ComponentID& id, int data1);
int Send(Type type, const Player::ComponentID& id, int data1, int data2);
int Send(Type type, const Player::ComponentID& id, int data1, int data2, int data3);
int Send(Type type, const Player::ComponentID& id, float data1);
int Send(Type type, const Player::ComponentID& id, FixedPointT<8> value);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot);
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other);
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other, int data1, int data2);
int Send(Type type, const Player::ComponentID& id, const Player::ComponentID& other, int data1, int data2, int data3);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, int data1, int data2);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, int data1, int data2, int data3);
int Send(Type type, int data1);
int Send(Type type, int data1, int data2);
int Send(Type type, int data1, int data2, int data3);
int Send(Type type, const Simulation::PlotCoord& plot);
int Send(Type type, const Simulation::PlotCoord& plot, int data1);
int Send(Type type, const Simulation::PlotCoord& plot, int data1, int data2);
int Send(Type type, const Simulation::PlotCoord& plot, int data1, int data2, int data3);
int Send(unsigned event, const Data::TypedVariantMap& parameters);
int Send(unsigned event, const Data::TypedVariantVectorMap& parameters);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message, int data1, int data2);
int Send(Type type, const Player::ComponentID& id, const Simulation::PlotCoord& plot, Localization::String& message, float data1, float data2);
int Send(Type type, const Value& a);
int Send(Type type, const Value& a, const Value& b);
int Send(Type type, const Value& a, const Value& b, const Value& c);
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d);
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e);
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e, const Value& f);
int Send(Type type, const Value& a, const Value& b, const Value& c, const Value& d, const Value& e, const Value& f, const Value& g);

} // namespace GameCore::Reporting::Event
