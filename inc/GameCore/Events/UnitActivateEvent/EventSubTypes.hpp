#pragma once

#include "Libraries.hpp"

namespace GameCore::Events::UnitActivateEvent {

enum class EventSubTypes : unsigned int { CREATE_GREAT_WORK = 306853151, CREATE_DISTRICT = static_cast<unsigned int>(-1318797236), CREATE_WONDER = static_cast<unsigned int>(-1565627832), CREATE_IMPROVEMENT = static_cast<unsigned int>(-414333283), CREATE_ROUTE = 1531636673, CLEAR_CONTAMINATION = 1112582991, CONVERT_BARBARIAN = 1892712414, EVANGELIZE_BELIEF = 385235009, EXTRACT_ARTIFACT = 1133412002, FOUND_CITY = static_cast<unsigned int>(-1828126782), FOUND_RELIGION = static_cast<unsigned int>(-1529151563), REMOVE_HERESY = 288665268, SPREAD_RELIGION = static_cast<unsigned int>(-806509670), SPREAD_DISSENT = 1062098458, HARVEST_RESOURCE = 422313589, LAUNCH_INQUISITION = 1662217542, CREATE_TRADE_ROUTE = 1760038764, PILLAGE = static_cast<unsigned int>(-318354571), PLANT_FOREST = static_cast<unsigned int>(-289600180), REMOVE_FEATURE = static_cast<unsigned int>(-1308035672), REPAIR = static_cast<unsigned int>(-2115826600), GIVE_RELIGIOUS_HEAL = static_cast<unsigned int>(-61448258), ACCEPT_RELIGIOUS_HEAL = static_cast<unsigned int>(-1931863034), TOURISM_BOMB = 1204466125, PET_THE_DOG = static_cast<unsigned int>(-389316274), };

} // namespace GameCore::Events::UnitActivateEvent
