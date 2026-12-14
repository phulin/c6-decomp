cmake_minimum_required(VERSION 3.20)
project(c6_decomp LANGUAGES CXX)

option(C6_CHECKS "Build standalone checks for the C++ functions" OFF)
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -fno-fast-math -ffp-contract=off)
endif()

find_library(C6_SQLITE3 NAMES sqlite3 libsqlite3.so.0 REQUIRED)
add_library(c6 STATIC
    src/GameCore/Definition/collection_storage.cpp
    src/GameCore/Definition/converter.cpp
    src/GameCore/Definition/i_properties.cpp
    src/GameCore/Utilities/utilities.cpp
    src/GameEffects/type_info.cpp
    src/c6/ai_cities/ai_cities.cpp
    src/c6/apostle_operations/apostle_operations.cpp
    src/c6/appeal.cpp
    src/c6/autoplay.cpp
    src/c6/blocking.cpp
    src/c6/builder/builder.cpp
    src/c6/builder/builder_operations.cpp
    src/c6/calendar.cpp
    src/c6/capabilities/capabilities.cpp
    src/c6/city_combat/city_range_attack.cpp
    src/c6/city_combat_state.cpp
    src/c6/city_command_requests/city_command_requests.cpp
    src/c6/city_commands.cpp
    src/c6/city_operation_requests.cpp
    src/c6/city_stream.cpp
    src/c6/city_transfer/building_overrides.cpp
    src/c6/city_transfer/city_transfer.cpp
    src/c6/city_turn.cpp
    src/c6/city_yield.cpp
    src/c6/civics/civics.cpp
    src/c6/civics_commands/civics_commands.cpp
    src/c6/clan_actions.cpp
    src/c6/clan_entry.cpp
    src/c6/cleanup_orders/cleanup_orders.cpp
    src/c6/climate/climate.cpp
    src/c6/coastal_raid/coastal_raid.cpp
    src/c6/combat.cpp
    src/c6/combat/combat_effects.cpp
    src/c6/components/archaeology.cpp
    src/c6/components/game_components.cpp
    src/c6/components/game_name_manager.cpp
    src/c6/components/world_turn.cpp
    src/c6/congress/congress.cpp
    src/c6/contact/contact.cpp
    src/c6/culture_operations/culture_operations.cpp
    src/c6/culture_operations/parks.cpp
    src/c6/deal_messages/deal_messages.cpp
    src/c6/deals/deal_terms.cpp
    src/c6/deals/deals.cpp
    src/c6/decision_expiry.cpp
    src/c6/deploy_operations/deploy_operations.cpp
    src/c6/diplomacy/actions.cpp
    src/c6/diplomacy/blackboard.cpp
    src/c6/diplomacy/diplomacy.cpp
    src/c6/diplomacy/effects.cpp
    src/c6/diplomacy/messages.cpp
    src/c6/diplomacy/relations.cpp
    src/c6/diplomacy/state.cpp
    src/c6/diplomacy/treaty_terms.cpp
    src/c6/diplomacy/war_declaration.cpp
    src/c6/disaster_damage/disaster_damage.cpp
    src/c6/dismissal_commands/dismissal_commands.cpp
    src/c6/district_instance.cpp
    src/c6/district_placement.cpp
    src/c6/elimination/elimination.cpp
    src/c6/emergency/emergency.cpp
    src/c6/eras/eras.cpp
    src/c6/espionage.cpp
    src/c6/formation_commands/formation_commands.cpp
    src/c6/fortify/fortify.cpp
    src/c6/found_city/city_state.cpp
    src/c6/found_city/found_city.cpp
    src/c6/found_city/placement_rules.cpp
    src/c6/found_city/player_cities_stream.cpp
    src/c6/fractal/fractal.cpp
    src/c6/game.cpp
    src/c6/game_climate.cpp
    src/c6/geometry.cpp
    src/c6/gossip/gossip.cpp
    src/c6/governors/governor_effects.cpp
    src/c6/governors/governor_requirements.cpp
    src/c6/governors/governors.cpp
    src/c6/great_people/great_action_effects.cpp
    src/c6/great_people/great_activation.cpp
    src/c6/great_people/great_effects.cpp
    src/c6/great_people/great_grants.cpp
    src/c6/great_people/great_people.cpp
    src/c6/growth.cpp
    src/c6/growth_effects/growth_effects.cpp
    src/c6/harvest/harvest.cpp
    src/c6/healing.cpp
    src/c6/heroes.cpp
    src/c6/history/cities.cpp
    src/c6/history/climate_trade.cpp
    src/c6/history/construction.cpp
    src/c6/history/history.cpp
    src/c6/history/queries.cpp
    src/c6/history/religion.cpp
    src/c6/history/results.cpp
    src/c6/history/stream.cpp
    src/c6/history/units.cpp
    src/c6/hotseat.cpp
    src/c6/hotseat_units.cpp
    src/c6/identity/identity.cpp
    src/c6/identity/identity_effects.cpp
    src/c6/improvement_capture.cpp
    src/c6/improvement_entry.cpp
    src/c6/influence/envoy_orders.cpp
    src/c6/influence/influence.cpp
    src/c6/initialization/configuration_map.cpp
    src/c6/initialization/configuration_utility.cpp
    src/c6/initialization/discovery.cpp
    src/c6/initialization/district_stream.cpp
    src/c6/initialization/game_instance.cpp
    src/c6/initialization/game_stream.cpp
    src/c6/initialization/initialization.cpp
    src/c6/initialization/leader_setup.cpp
    src/c6/initialization/map_generation.cpp
    src/c6/initialization/player_council_stream.cpp
    src/c6/initialization/player_diplomacy_stream.cpp
    src/c6/initialization/player_economy_stream.cpp
    src/c6/initialization/player_events.cpp
    src/c6/initialization/player_faith_stream.cpp
    src/c6/initialization/player_governor_stream.cpp
    src/c6/initialization/player_heroes_stream.cpp
    src/c6/initialization/player_names.cpp
    src/c6/initialization/player_property_stream.cpp
    src/c6/initialization/player_quests_stream.cpp
    src/c6/initialization/player_spy_stream.cpp
    src/c6/initialization/player_stats_stream.cpp
    src/c6/initialization/player_stream.cpp
    src/c6/initialization/player_trade_stream.cpp
    src/c6/initialization/start_regions.cpp
    src/c6/initialization/starting_grants.cpp
    src/c6/initialization/unit_stream.cpp
    src/c6/luxury.cpp
    src/c6/map/instance.cpp
    src/c6/map/stream.cpp
    src/c6/map/territory_builder.cpp
    src/c6/map_turn.cpp
    src/c6/melee_operations/melee_operations.cpp
    src/c6/message_stream/economic_stream.cpp
    src/c6/message_stream/property_stream.cpp
    src/c6/messages/messages.cpp
    src/c6/modifiers/attachment_effects.cpp
    src/c6/modifiers/collections/combat.cpp
    src/c6/modifiers/collections/diplomatic.cpp
    src/c6/modifiers/collections/roster.cpp
    src/c6/modifiers/collections/trade.cpp
    src/c6/modifiers/events/effect_owners.cpp
    src/c6/modifiers/events/external_types.cpp
    src/c6/modifiers/events/gameplay_events.cpp
    src/c6/modifiers/events/interfaces_objects.cpp
    src/c6/modifiers/events/objects/alliance.cpp
    src/c6/modifiers/events/objects/artifact_extraction.cpp
    src/c6/modifiers/events/objects/combat_results.cpp
    src/c6/modifiers/events/objects/congress.cpp
    src/c6/modifiers/events/objects/emergency.cpp
    src/c6/modifiers/events/objects/game.cpp
    src/c6/modifiers/events/objects/potential_trade_route.cpp
    src/c6/modifiers/events/objects/trade_route.cpp
    src/c6/modifiers/events/objects/unit_death.cpp
    src/c6/modifiers/game_effect_events.cpp
    src/c6/modifiers/grant_tourism_per_excess_luxuries.cpp
    src/c6/modifiers/grant_yield_per_excess_luxuries.cpp
    src/c6/modifiers/grant_yield_per_feature_type_in_city.cpp
    src/c6/modifiers/instance.cpp
    src/c6/modifiers/modifier_arguments.cpp
    src/c6/modifiers/modifier_system.cpp
    src/c6/modifiers/modifiers.cpp
    src/c6/modifiers/purchase_production_in_city.cpp
    src/c6/modifiers/world_effects.cpp
    src/c6/monopolies/monopolies.cpp
    src/c6/movement/movement.cpp
    src/c6/movement/movement_effects.cpp
    src/c6/movement/unit_modifiers.cpp
    src/c6/movement_operations/movement_operations.cpp
    src/c6/npc.cpp
    src/c6/pillage.cpp
    src/c6/player_districts.cpp
    src/c6/player_effects/player_bonuses.cpp
    src/c6/player_effects/player_effects.cpp
    src/c6/player_effects/player_grants.cpp
    src/c6/player_operations/player_operation_requests.cpp
    src/c6/player_operations/player_operations.cpp
    src/c6/plot_effects.cpp
    src/c6/plot_yield/district_adjacency.cpp
    src/c6/plot_yield/player.cpp
    src/c6/plot_yield/plot_views.cpp
    src/c6/plot_yield/plot_yield.cpp
    src/c6/policies/policies.cpp
    src/c6/power.cpp
    src/c6/production.cpp
    src/c6/production_commands/production_commands.cpp
    src/c6/production_modifiers/production_modifiers.cpp
    src/c6/production_stream.cpp
    src/c6/purchase.cpp
    src/c6/purchase_effects/purchase_effects.cpp
    src/c6/quests/quests.cpp
    src/c6/random.cpp
    src/c6/random_events/random_events.cpp
    src/c6/ranged_operations/air_operations.cpp
    src/c6/ranged_operations/combat_results.cpp
    src/c6/ranged_operations/ranged_operations.cpp
    src/c6/rebase.cpp
    src/c6/regions/map_analysis.cpp
    src/c6/regions/regions.cpp
    src/c6/relics/relics.cpp
    src/c6/religion/found_religion.cpp
    src/c6/religion/religion.cpp
    src/c6/religion_effects/religion_effects.cpp
    src/c6/religious_actions/religious_actions.cpp
    src/c6/religious_units/religious_units.cpp
    src/c6/relocation_commands/relocation_commands.cpp
    src/c6/reporting/event_units.cpp
    src/c6/reporting/notifications/boost_civic.cpp
    src/c6/reporting/notifications/boost_tech.cpp
    src/c6/reporting/notifications/civic_discovered.cpp
    src/c6/reporting/notifications/dedication_quest.cpp
    src/c6/reporting/notifications/emergency_happenings.cpp
    src/c6/reporting/notifications/pride_moment_recorded.cpp
    src/c6/reporting/notifications/reciprocal_player.cpp
    src/c6/reporting/notifications/tech_discovered.cpp
    src/c6/reporting_notification.cpp
    src/c6/requirements/city.cpp
    src/c6/requirements/city_event.cpp
    src/c6/requirements/collection.cpp
    src/c6/requirements/combat.cpp
    src/c6/requirements/conquest.cpp
    src/c6/requirements/continent.cpp
    src/c6/requirements/diplomatic.cpp
    src/c6/requirements/emergency.cpp
    src/c6/requirements/envoy.cpp
    src/c6/requirements/game.cpp
    src/c6/requirements/player.cpp
    src/c6/requirements/plot.cpp
    src/c6/requirements/plot_unit.cpp
    src/c6/requirements/relation.cpp
    src/c6/requirements/religion.cpp
    src/c6/requirements/requirement_system.cpp
    src/c6/requirements/requirements.cpp
    src/c6/requirements/resource.cpp
    src/c6/requirements/standing.cpp
    src/c6/requirements/treaty.cpp
    src/c6/requirements/unit.cpp
    src/c6/requirements/victory.cpp
    src/c6/research/research.cpp
    src/c6/research/research_catalog.cpp
    src/c6/research/research_init.cpp
    src/c6/research/stream/research_stream.cpp
    src/c6/research_effects/research_effects.cpp
    src/c6/resource_effects/resource_effects.cpp
    src/c6/resource_reveal/resource_reveal.cpp
    src/c6/rest_repair/rest_repair.cpp
    src/c6/rivers.cpp
    src/c6/rock_band_effects/rock_band_effects.cpp
    src/c6/routes/routes.cpp
    src/c6/rules/buildings/buildings.cpp
    src/c6/rules/cities/cities.cpp
    src/c6/rules/civics/civics.cpp
    src/c6/rules/civics/civics_shared.cpp
    src/c6/rules/civilizations/civilizations.cpp
    src/c6/rules/civilizations/civilizations_shared.cpp
    src/c6/rules/era/era.cpp
    src/c6/rules/governments/governments.cpp
    src/c6/rules/governments/governments_shared.cpp
    src/c6/rules/religions/religions.cpp
    src/c6/rules/religions/religions_shared.cpp
    src/c6/rules/rules_catalog.cpp
    src/c6/rules/techs/techs.cpp
    src/c6/rules/techs/techs_shared.cpp
    src/c6/score/score.cpp
    src/c6/secret_societies/secret_societies.cpp
    src/c6/skip_turn/skip_turn.cpp
    src/c6/spy_operations.cpp
    src/c6/stats/game_stats.cpp
    src/c6/stats/stats.cpp
    src/c6/stockpile.cpp
    src/c6/stopwatch.cpp
    src/c6/teleport_operations/teleport_operations.cpp
    src/c6/teleport_operations/unit_teleport.cpp
    src/c6/terrain/terrain.cpp
    src/c6/tourism/tourism.cpp
    src/c6/tourism/tourism_effects.cpp
    src/c6/trade/trade.cpp
    src/c6/trade/trade_paths.cpp
    src/c6/trade/trade_requirements.cpp
    src/c6/trade_effects/trade_effects.cpp
    src/c6/trade_operations/trade_operations.cpp
    src/c6/training.cpp
    src/c6/treasury.cpp
    src/c6/tribe_conversion.cpp
    src/c6/tribe_lifecycle.cpp
    src/c6/turn.cpp
    src/c6/turn_stream.cpp
    src/c6/unit_activation.cpp
    src/c6/unit_commands/unit_commands.cpp
    src/c6/unit_lifetime/unit_lifetime.cpp
    src/c6/unit_operations/unit_operation_stream.cpp
    src/c6/unit_operations/unit_operations.cpp
    src/c6/unit_owner/unit_owner.cpp
    src/c6/unit_pillage/unit_pillage.cpp
    src/c6/unit_progression/unit_progression.cpp
    src/c6/unit_sight/unit_sight.cpp
    src/c6/unit_state/unit_state.cpp
    src/c6/unit_upgrade/unit_upgrade.cpp
    src/c6/victory/team_victory.cpp
    src/c6/victory/victory.cpp
    src/c6/village/village.cpp
    src/c6/visibility/sight_sharing.cpp
    src/c6/visibility/visibility.cpp
    src/c6/weather/weather.cpp
    src/c6/weighted/utilities_weighted_vector.cpp
    src/c6/wonders/wonders.cpp
    src/c6/world/fallout.cpp
    src/c6/yield_effects/yield_effects.cpp
    src/c6/yield_monitor/yield_monitor.cpp
)
target_include_directories(c6 PUBLIC include PRIVATE src)
target_link_libraries(c6 PRIVATE ${C6_SQLITE3})
target_compile_features(c6 PUBLIC cxx_std_20)

add_executable(c6-decomp src/main.cpp)
target_link_libraries(c6-decomp PRIVATE c6)

if(C6_CHECKS)
    function(c6_check name source)
        add_executable(check_${name} tests/${source}.cpp)
        target_include_directories(check_${name} PRIVATE tests)
        target_link_libraries(check_${name} PRIVATE c6)
    endfunction()
    c6_check(ai_cities c6/ai_cities/ai_cities)
    c6_check(apostle_operations c6/apostle_operations/apostle_operations)
    c6_check(appeal c6/appeal)
    c6_check(archaeology c6/components/archaeology)
    c6_check(attachment_effects c6/modifiers/attachment_effects)
    c6_check(autoplay c6/autoplay)
    c6_check(blocking c6/blocking)
    c6_check(builder c6/builder/builder)
    c6_check(builder_operations c6/builder/builder_operations)
    c6_check(calendar c6/calendar)
    c6_check(capabilities c6/capabilities/capabilities)
    c6_check(city_combat_state c6/city_combat_state)
    c6_check(city_command_requests c6/city_command_requests/city_command_requests)
    c6_check(city_commands c6/city_commands)
    c6_check(city_event_requirements c6/requirements/city_event)
    c6_check(city_operation_requests c6/city_operation_requests)
    c6_check(city_range_attack c6/city_combat/city_range_attack)
    c6_check(city_requirements c6/requirements/city)
    c6_check(city_rewards c6/modifiers/city_rewards)
    c6_check(city_state c6/found_city/city_state)
    c6_check(city_stream c6/city_stream)
    c6_check(city_transfer c6/city_transfer/city_transfer)
    c6_check(city_turn c6/city_turn)
    c6_check(city_yield c6/city_yield)
    c6_check(civics c6/civics/civics)
    c6_check(civics_commands c6/civics_commands/civics_commands)
    c6_check(clan_actions c6/clan_actions)
    c6_check(clan_entry c6/clan_entry)
    c6_check(cleanup_orders c6/cleanup_orders/cleanup_orders)
    c6_check(climate c6/climate/climate)
    c6_check(coastal_raid c6/coastal_raid/coastal_raid)
    c6_check(collection_requirements c6/requirements/collection)
    c6_check(combat c6/combat)
    c6_check(combat_collections c6/modifiers/collections/combat)
    c6_check(combat_effects c6/combat/combat_effects)
    c6_check(combat_requirements c6/requirements/combat)
    c6_check(combat_results c6/ranged_operations/combat_results)
    c6_check(configuration_map c6/initialization/configuration_map)
    c6_check(configuration_utility c6/initialization/configuration_utility)
    c6_check(congress c6/congress/congress)
    c6_check(contact c6/contact/contact)
    c6_check(continent_requirements c6/requirements/continent)
    c6_check(culture_operations c6/culture_operations/culture_operations)
    c6_check(deal_messages c6/deal_messages/deal_messages)
    c6_check(deal_terms c6/deals/deal_terms)
    c6_check(deals c6/deals/deals)
    c6_check(decision_expiry c6/decision_expiry)
    c6_check(definition_collections GameCore/Definition/collection_storage)
    c6_check(definition_converter GameCore/Definition/converter)
    c6_check(definition_properties GameCore/Definition/i_properties)
    c6_check(definition_scalars GameCore/Definition/scalars)
    c6_check(definition_values GameCore/Definition/values)
    c6_check(deploy_operations c6/deploy_operations/deploy_operations)
    c6_check(diplomacy c6/diplomacy/diplomacy)
    c6_check(diplomacy_actions c6/diplomacy/actions)
    c6_check(diplomacy_blackboard c6/diplomacy/blackboard)
    c6_check(diplomacy_effects c6/diplomacy/effects)
    c6_check(diplomacy_messages c6/diplomacy/messages)
    c6_check(diplomacy_state c6/diplomacy/state)
    c6_check(diplomatic_collections c6/modifiers/collections/diplomatic)
    c6_check(diplomatic_requirements c6/requirements/diplomatic)
    c6_check(disaster_damage c6/disaster_damage/disaster_damage)
    c6_check(discovery c6/initialization/discovery)
    c6_check(dismissal_commands c6/dismissal_commands/dismissal_commands)
    c6_check(district_adjacency c6/plot_yield/district_adjacency)
    c6_check(district_instance c6/district_instance)
    c6_check(district_placement c6/district_placement)
    c6_check(district_stream c6/initialization/district_stream)
    c6_check(economic_stream c6/message_stream/economic_stream)
    c6_check(effect_owners c6/modifiers/events/effect_owners)
    c6_check(elimination c6/elimination/elimination)
    c6_check(emergency c6/emergency/emergency)
    c6_check(emergency_requirements c6/requirements/emergency)
    c6_check(envoy_orders c6/influence/envoy_orders)
    c6_check(envoy_requirements c6/requirements/envoy)
    c6_check(eras c6/eras/eras)
    c6_check(espionage c6/espionage)
    c6_check(fallout c6/world/fallout)
    c6_check(formation_commands c6/formation_commands/formation_commands)
    c6_check(fortify c6/fortify/fortify)
    c6_check(found_city c6/found_city/found_city)
    c6_check(found_religion c6/religion/found_religion)
    c6_check(fractal c6/fractal/fractal)
    c6_check(game c6/game)
    c6_check(game_climate c6/game_climate)
    c6_check(game_components c6/components/game_components)
    c6_check(game_effect_events c6/modifiers/game_effect_events)
    c6_check(game_effects_external_types c6/modifiers/events/external_types)
    c6_check(game_effects_instance c6/modifiers/instance)
    c6_check(game_effects_interfaces_objects c6/modifiers/events/interfaces_objects)
    c6_check(game_effects_objects_alliance c6/modifiers/events/objects/alliance)
    c6_check(game_effects_objects_artifact_extraction c6/modifiers/events/objects/artifact_extraction)
    c6_check(game_effects_objects_combat_results c6/modifiers/events/objects/combat_results)
    c6_check(game_effects_objects_congress c6/modifiers/events/objects/congress)
    c6_check(game_effects_objects_emergency c6/modifiers/events/objects/emergency)
    c6_check(game_effects_objects_game c6/modifiers/events/objects/game)
    c6_check(game_effects_objects_potential_trade_route c6/modifiers/events/objects/potential_trade_route)
    c6_check(game_effects_objects_trade_route c6/modifiers/events/objects/trade_route)
    c6_check(game_effects_objects_unit_death c6/modifiers/events/objects/unit_death)
    c6_check(game_effects_type_info GameEffects/type_info)
    c6_check(game_name_manager c6/components/game_name_manager)
    c6_check(game_requirements c6/requirements/game)
    c6_check(game_stats c6/stats/game_stats)
    c6_check(game_stream c6/initialization/game_stream)
    c6_check(gameplay_events c6/modifiers/events/gameplay_events)
    c6_check(geometry c6/geometry)
    c6_check(governor_effects c6/governors/governor_effects)
    c6_check(governor_requirements c6/governors/governor_requirements)
    c6_check(governors c6/governors/governors)
    c6_check(great_action_effects c6/great_people/great_action_effects)
    c6_check(great_activation c6/great_people/great_activation)
    c6_check(great_effects c6/great_people/great_effects)
    c6_check(great_grants c6/great_people/great_grants)
    c6_check(great_people c6/great_people/great_people)
    c6_check(growth c6/growth)
    c6_check(growth_effects c6/growth_effects/growth_effects)
    c6_check(harvest c6/harvest/harvest)
    c6_check(healing c6/healing)
    c6_check(heroes c6/heroes)
    c6_check(history c6/history/history)
    c6_check(history_cities c6/history/cities)
    c6_check(history_climate_trade c6/history/climate_trade)
    c6_check(history_construction c6/history/construction)
    c6_check(history_religion c6/history/religion)
    c6_check(history_results c6/history/results)
    c6_check(history_stream c6/history/stream)
    c6_check(history_units c6/history/units)
    c6_check(hotseat_policies c6/hotseat_policies)
    c6_check(hotseat_units c6/hotseat_units)
    c6_check(identity c6/identity/identity)
    c6_check(identity_effects c6/identity/identity_effects)
    c6_check(improvement_capture c6/improvement_capture)
    c6_check(improvement_entry c6/improvement_entry)
    c6_check(influence c6/influence/influence)
    c6_check(initialization c6/initialization/initialization)
    c6_check(leader_setup c6/initialization/leader_setup)
    c6_check(luxury c6/luxury)
    c6_check(map_generation c6/initialization/map_generation)
    c6_check(map_instance c6/map/instance)
    c6_check(map_stream c6/map/stream)
    c6_check(map_turn c6/map_turn)
    c6_check(melee_operations c6/melee_operations/melee_operations)
    c6_check(messages c6/messages/messages)
    c6_check(modifier_arguments c6/modifiers/modifier_arguments)
    c6_check(modifier_system c6/modifiers/modifier_system)
    c6_check(modifiers c6/modifiers/modifiers)
    c6_check(monopolies c6/monopolies/monopolies)
    c6_check(movement c6/movement/movement)
    c6_check(movement_effects c6/movement/movement_effects)
    c6_check(movement_operations c6/movement_operations/movement_operations)
    c6_check(npc c6/npc)
    c6_check(owner_effects c6/modifiers/owner_effects)
    c6_check(parameter_views c6/modifiers/parameter_views)
    c6_check(parks c6/culture_operations/parks)
    c6_check(pillage c6/pillage)
    c6_check(placement_rules c6/found_city/placement_rules)
    c6_check(player_bonuses c6/player_effects/player_bonuses)
    c6_check(player_cities_stream c6/found_city/player_cities_stream)
    c6_check(player_council_stream c6/initialization/player_council_stream)
    c6_check(player_diplomacy_stream c6/initialization/player_diplomacy_stream)
    c6_check(player_districts c6/player_districts)
    c6_check(player_economy_stream c6/initialization/player_economy_stream)
    c6_check(player_effects c6/player_effects/player_effects)
    c6_check(player_events c6/initialization/player_events)
    c6_check(player_faith_stream c6/initialization/player_faith_stream)
    c6_check(player_governor_stream c6/initialization/player_governor_stream)
    c6_check(player_grants c6/player_effects/player_grants)
    c6_check(player_heroes_stream c6/initialization/player_heroes_stream)
    c6_check(player_names c6/initialization/player_names)
    c6_check(player_operation_requests c6/player_operations/player_operation_requests)
    c6_check(player_operations c6/player_operations/player_operations)
    c6_check(player_property_stream c6/initialization/player_property_stream)
    c6_check(player_quests_stream c6/initialization/player_quests_stream)
    c6_check(player_requirements c6/requirements/player)
    c6_check(player_spy_stream c6/initialization/player_spy_stream)
    c6_check(player_stats_stream c6/initialization/player_stats_stream)
    c6_check(player_trade_stream c6/initialization/player_trade_stream)
    c6_check(plot_effects c6/plot_effects)
    c6_check(plot_requirements c6/requirements/plot)
    c6_check(plot_unit_requirements c6/requirements/plot_unit)
    c6_check(plot_views c6/plot_yield/plot_views)
    c6_check(plot_yield c6/plot_yield/plot_yield)
    c6_check(policies c6/policies/policies)
    c6_check(power c6/power)
    c6_check(production c6/production)
    c6_check(production_commands c6/production_commands/production_commands)
    c6_check(production_modifiers c6/production_modifiers/production_modifiers)
    c6_check(production_stream c6/production_stream)
    c6_check(purchase c6/purchase)
    c6_check(purchase_effects c6/purchase_effects/purchase_effects)
    c6_check(quests c6/quests/quests)
    c6_check(random c6/random)
    c6_check(random_events c6/random_events/random_events)
    c6_check(ranged_operations c6/ranged_operations/ranged_operations)
    c6_check(rebase c6/rebase)
    c6_check(regions c6/regions/regions)
    c6_check(relation_requirements c6/requirements/relation)
    c6_check(relations c6/diplomacy/relations)
    c6_check(relics c6/relics/relics)
    c6_check(religion c6/religion/religion)
    c6_check(religion_effects c6/religion_effects/religion_effects)
    c6_check(religion_requirements c6/requirements/religion)
    c6_check(religious_actions c6/religious_actions/religious_actions)
    c6_check(religious_units c6/religious_units/religious_units)
    c6_check(relocation_commands c6/relocation_commands/relocation_commands)
    c6_check(reporting_event_units c6/reporting/event_units)
    c6_check(reporting_notification c6/reporting_notification)
    c6_check(requirement_system c6/requirements/requirement_system)
    c6_check(requirement_types c6/requirement_types)
    c6_check(requirements c6/requirements/requirements)
    c6_check(research c6/research/research)
    c6_check(research_catalog c6/research/research_catalog)
    c6_check(research_effects c6/research_effects/research_effects)
    c6_check(research_init c6/research/research_init)
    c6_check(research_stream c6/research/stream/research_stream)
    c6_check(resource_effects c6/resource_effects/resource_effects)
    c6_check(resource_requirements c6/requirements/resource)
    c6_check(resource_reveal c6/resource_reveal/resource_reveal)
    c6_check(rest_repair c6/rest_repair/rest_repair)
    c6_check(rivers c6/rivers)
    c6_check(rock_band_effects c6/rock_band_effects/rock_band_effects)
    c6_check(roster_collections c6/modifiers/collections/roster)
    c6_check(routes c6/routes/routes)
    c6_check(rule_services c6/rule_services)
    c6_check(rules c6/rules)
    c6_check(rules_catalog c6/rules/rules_catalog)
    c6_check(rules_cities c6/rules/cities/cities)
    c6_check(score c6/score/score)
    c6_check(secret_societies c6/secret_societies/secret_societies)
    c6_check(sight_sharing c6/visibility/sight_sharing)
    c6_check(skip_turn c6/skip_turn/skip_turn)
    c6_check(spy_operations c6/spy_operations)
    c6_check(standing_requirements c6/requirements/standing)
    c6_check(start_regions c6/initialization/start_regions)
    c6_check(starting_grants c6/initialization/starting_grants)
    c6_check(stats c6/stats/stats)
    c6_check(stockpile c6/stockpile)
    c6_check(stopwatch c6/stopwatch)
    c6_check(team_victory c6/victory/team_victory)
    c6_check(teleport_operations c6/teleport_operations/teleport_operations)
    c6_check(terrain c6/terrain/terrain)
    c6_check(territory_builder c6/map/territory_builder)
    c6_check(tourism c6/tourism/tourism)
    c6_check(tourism_effects c6/tourism/tourism_effects)
    c6_check(trade c6/trade/trade)
    c6_check(trade_collections c6/modifiers/collections/trade)
    c6_check(trade_effects c6/trade_effects/trade_effects)
    c6_check(trade_operations c6/trade_operations/trade_operations)
    c6_check(trade_paths c6/trade/trade_paths)
    c6_check(trade_requirements c6/trade/trade_requirements)
    c6_check(training c6/training)
    c6_check(treasury c6/treasury)
    c6_check(treaty_requirements c6/requirements/treaty)
    c6_check(treaty_terms c6/diplomacy/treaty_terms)
    c6_check(tribe_conversion c6/tribe_conversion)
    c6_check(tribe_lifecycle c6/tribe_lifecycle)
    c6_check(turn c6/turn)
    c6_check(unit_activation c6/unit_activation)
    c6_check(unit_commands c6/unit_commands/unit_commands)
    c6_check(unit_lifetime c6/unit_lifetime/unit_lifetime)
    c6_check(unit_modifiers c6/movement/unit_modifiers)
    c6_check(unit_operations c6/unit_operations/unit_operations)
    c6_check(unit_owner c6/unit_owner/unit_owner)
    c6_check(unit_pillage c6/unit_pillage/unit_pillage)
    c6_check(unit_progression c6/unit_progression/unit_progression)
    c6_check(unit_requirements c6/requirements/unit)
    c6_check(unit_sight c6/unit_sight/unit_sight)
    c6_check(unit_state c6/unit_state/unit_state)
    c6_check(unit_stream c6/initialization/unit_stream)
    c6_check(unit_upgrade c6/unit_upgrade/unit_upgrade)
    c6_check(utilities GameCore/Utilities/utilities)
    c6_check(utilities_weighted_vector c6/weighted/utilities_weighted_vector)
    c6_check(templates c6/templates)
    c6_check(victory c6/victory/victory)
    c6_check(village c6/village/village)
    c6_check(visibility c6/visibility/visibility)
    c6_check(war_declaration c6/diplomacy/war_declaration)
    c6_check(weather c6/weather/weather)
    c6_check(wonders c6/wonders/wonders)
    c6_check(world_effects c6/modifiers/world_effects)
    c6_check(yield_effects c6/yield_effects/yield_effects)
    c6_check(yield_monitor c6/yield_monitor/yield_monitor)
endif()

# Compile the address-bearing native methods into the simulator. Batching only
# these translation units avoids re-parsing the same native types thousands of times.
file(GLOB_RECURSE xp2_sources CONFIGURE_DEPENDS src/xp2/*.cpp)
add_library(xp2 OBJECT ${xp2_sources})
target_include_directories(xp2 PRIVATE include)
target_compile_features(xp2 PRIVATE cxx_std_20)
set_target_properties(xp2 PROPERTIES UNITY_BUILD ON UNITY_BUILD_BATCH_SIZE 80)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(xp2 PRIVATE -Wno-unused-parameter)
endif()
target_link_libraries(c6 PRIVATE xp2)
