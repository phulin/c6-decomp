//! Run the C++ checks built by CMake through the workspace test runner.
use std::{path::PathBuf, process::Command};

fn build() -> PathBuf {
    let root = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
    root.join(std::env::var_os("C6_BUILD").unwrap_or_else(|| "target/cpp".into()))
        .canonicalize()
        .expect("Configure and build with -DC6_CHECKS=ON first")
}

fn run(command: &mut Command) {
    let status = command
        .status()
        .unwrap_or_else(|err| panic!("{command:?} failed to start: {err}"));
    assert!(status.success(), "{command:?} failed with {status}");
}

macro_rules! cpp_checks {
    ($($name:ident),*) => {
        $(
            #[test]
            fn $name() {
                run(&mut Command::new(build().join(concat!("check_", stringify!($name)))));
            }
        )*
    };
}

cpp_checks!(auto_archive);
cpp_checks!(plot_events);
cpp_checks!(building_name, cached_gossip_string);
cpp_checks!(cache_accessors);
cpp_checks!(cache_snapshots);
cpp_checks!(city_event_stream);
cpp_checks!(city_snapshots);
cpp_checks!(city_live_fills);
cpp_checks!(cache_containers);
cpp_checks!(eastl);
cpp_checks!(core_auto_register, core_optional, core_parent_ptr, core_static_registry);
cpp_checks!(calendar, random, geometry, hex_grid, map_turn, terrain, rivers, visibility, contact, growth, combat, game);
cpp_checks!(export_lifetimes);
cpp_checks!(reflection_lifetimes);
cpp_checks!(definition_exports, definition_links, definition_repository, definition_row_lifetimes);
cpp_checks!(definition_accessors);
cpp_checks!(definition_scalars, definition_properties, definition_values);
cpp_checks!(definition_collections);
cpp_checks!(serialization_enums);
cpp_checks!(serialization_hash);
cpp_checks!(definition_builder_rows);
cpp_checks!(definition_builder_sql);
cpp_checks!(definition_property_assignments);
cpp_checks!(definition_property_builders);
cpp_checks!(rules_catalog, rule_services, rules_functions);
cpp_checks!(utilities_weighted_vector, utilities_functions);
cpp_checks!(signal_handles, templates, utility_templates);
cpp_checks!(type_lookups);

#[test]
#[ignore = "Requires a Lua 5.1 or LuaJIT runtime at CMake configuration time"]
fn lua_templates() {
    run(&mut Command::new(build().join("check_lua_templates")));
    run(&mut Command::new(build().join("check_lua_registration")));
    run(&mut Command::new(build().join("check_lua_script_lifetime")));
    run(&mut Command::new(build().join("check_lua_tribes")));
    run(&mut Command::new(build().join("check_lua_script_map")));
    run(&mut Command::new(build().join("check_lua_properties")));
    run(&mut Command::new(build().join("check_lua_game_effects")));
    run(&mut Command::new(build().join("check_lua_city")));
    run(&mut Command::new(build().join("check_lua_diplomacy")));
    run(&mut Command::new(build().join("check_lua_unit")));
    run(&mut Command::new(build().join("check_lua_roster")));
    run(&mut Command::new(build().join("check_lua_trade")));
    run(&mut Command::new(build().join("check_lua_progression")));
    run(&mut Command::new(build().join("check_lua_global_rules")));
}

cpp_checks!(utilities);
cpp_checks!(espionage_effects);
cpp_checks!(religious_actions_effects);
cpp_checks!(unit_actions_effects);
cpp_checks!(unit_combat_effects);
cpp_checks!(unit_healing_effects);
cpp_checks!(unit_progression_effects);
cpp_checks!(unit_modifiers);
cpp_checks!(combat_effects);
cpp_checks!(proposed_combat_effects);
cpp_checks!(city_rewards);
cpp_checks!(societies);
cpp_checks!(ranged_operations);
cpp_checks!(ranged_effects);
cpp_checks!(melee_operations);
cpp_checks!(sight_sharing);
cpp_checks!(unit_sight);
cpp_checks!(religion);
cpp_checks!(religion_effects);
cpp_checks!(player_faith_stream);
cpp_checks!(religion_requirements);

#[test]
#[ignore = "Requires checkpoint 203 and the Linux gameplay catalog"]
fn captured_city_faith() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/city_faith.py")
        .arg(build().join("check_religion_requirements")));
}

cpp_checks!(religious_units);
cpp_checks!(apostle_operations);
cpp_checks!(religious_actions);
cpp_checks!(found_religion);
cpp_checks!(player_operations);
cpp_checks!(player_operation_requests);
cpp_checks!(unit_commands);
cpp_checks!(execute_script);
cpp_checks!(fortify);
cpp_checks!(unit_activation);
cpp_checks!(unit_upgrade);
cpp_checks!(unit_progression);
cpp_checks!(rest_repair, healing);
cpp_checks!(npc);
cpp_checks!(operation_teams);
cpp_checks!(operation_team_tick);
cpp_checks!(tactical_recruitment);
cpp_checks!(tribe_lifecycle);
cpp_checks!(tribe_conversion);
cpp_checks!(clan_entry);
cpp_checks!(clan_actions);
cpp_checks!(ai_cities);
cpp_checks!(espionage);
cpp_checks!(player_spy_stream);
cpp_checks!(spy_operations);
cpp_checks!(requirements);
cpp_checks!(stopwatch);
cpp_checks!(modifiers);
cpp_checks!(roster_collections);
cpp_checks!(diplomatic_collections);
cpp_checks!(diplomatic_relation_effects);
cpp_checks!(trade_collections);
cpp_checks!(game_effects_interfaces_objects);
cpp_checks!(gossip_occurrence);
cpp_checks!(game_effects_registry);
cpp_checks!(game_summary_registry, interned_string);
cpp_checks!(game_effects_type_info);
cpp_checks!(game_effects_objects_congress);
cpp_checks!(game_effects_allocator);
cpp_checks!(game_effects_external_types);
cpp_checks!(game_effects_factories);
cpp_checks!(game_effects_metadata);
cpp_checks!(game_effects_objects_game);
cpp_checks!(game_effects_object_stream);
cpp_checks!(game_effects_objects_alliance);
cpp_checks!(game_effects_objects_emergency);
cpp_checks!(game_effects_objects_trade_route);
cpp_checks!(game_effects_objects_potential_trade_route);
cpp_checks!(game_effects_objects_artifact_extraction);
cpp_checks!(game_effects_objects_combat_results);
cpp_checks!(game_effects_objects_unit_death);
cpp_checks!(combat_collections);
cpp_checks!(combat_results);
cpp_checks!(path_cache, map_analysis, great_work_combo_info, deal_item_eval);
cpp_checks!(combat_requirements);
cpp_checks!(modifier_object_queries);
cpp_checks!(modifier_system);
cpp_checks!(attachment_effects, owner_effects);
cpp_checks!(world_effects);
cpp_checks!(game_effect_events);
cpp_checks!(effect_owners, game_effects_instance);
cpp_checks!(gameplay_events);
cpp_checks!(modifier_arguments);
cpp_checks!(lexical_conversion);
cpp_checks!(requirement_stream);
cpp_checks!(requirement_system);
cpp_checks!(collection_requirements);
cpp_checks!(relations);
cpp_checks!(monopolies);
cpp_checks!(economic_stream);
cpp_checks!(economic_effects);
cpp_checks!(plot_yield);
cpp_checks!(yield_monitor);
cpp_checks!(plot_views);
cpp_checks!(map_instance);
cpp_checks!(map_unit_container);
cpp_checks!(configuration_map, configuration_utility);
cpp_checks!(territory_builder);
cpp_checks!(map_stream);
cpp_checks!(serialization_array);
cpp_checks!(player_property_stream);
cpp_checks!(fractal);
cpp_checks!(plot_effects);
cpp_checks!(appeal);
cpp_checks!(resource_reveal);
cpp_checks!(city_yield);
cpp_checks!(yield_effects);
cpp_checks!(pillage);
cpp_checks!(district_adjacency);
cpp_checks!(district_placement);
cpp_checks!(district_instance, player_districts);
cpp_checks!(district_stream);
cpp_checks!(stockpile);
cpp_checks!(player_economy_stream);
cpp_checks!(resource_effects);
cpp_checks!(power);
cpp_checks!(growth_effects);
cpp_checks!(influence);
cpp_checks!(envoy_orders);
cpp_checks!(envoy_effects);
cpp_checks!(skip_turn);
cpp_checks!(sparse_plot_data);
cpp_checks!(unit_operations);
cpp_checks!(parameter_views);
cpp_checks!(definition_converter);
cpp_checks!(movement_operations);
cpp_checks!(teleport_operations);
cpp_checks!(deploy_operations);
cpp_checks!(policies);
cpp_checks!(civics_commands, hotseat_policies, hotseat_units);
cpp_checks!(capabilities, capabilities_functions);
cpp_checks!(luxury);
cpp_checks!(victory);
cpp_checks!(team_victory);
cpp_checks!(scenario_victory);
cpp_checks!(elimination);
cpp_checks!(behavior_tree_execution);
cpp_checks!(behavior_tree_storage);
cpp_checks!(blocking, decision_expiry, reporting_notification);
cpp_checks!(civics);
cpp_checks!(culture_effects);
cpp_checks!(tourism);
cpp_checks!(tourism_effects);
cpp_checks!(culture_operations);
cpp_checks!(parks);
cpp_checks!(rock_band_effects);
cpp_checks!(archaeology);
cpp_checks!(archaeology_effects);
cpp_checks!(identity);
cpp_checks!(identity_effects);
cpp_checks!(governors);
cpp_checks!(player_governor_stream);
cpp_checks!(secret_societies);
cpp_checks!(governor_effects);
cpp_checks!(governor_requirements);
cpp_checks!(city_requirements);
cpp_checks!(congress);
cpp_checks!(congress_effects);
cpp_checks!(player_council_stream);
cpp_checks!(eras);
cpp_checks!(era_effects);
cpp_checks!(history);
cpp_checks!(history_stream);
cpp_checks!(player_names);
cpp_checks!(game_name_manager);
cpp_checks!(history_cities);
cpp_checks!(history_construction);
cpp_checks!(history_religion);
cpp_checks!(history_units);
cpp_checks!(history_climate_trade);
cpp_checks!(history_results);
cpp_checks!(city_transfer);
cpp_checks!(autoplay);
cpp_checks!(discovery);
cpp_checks!(heroes);
cpp_checks!(hero_commands);
cpp_checks!(player_heroes_stream);
cpp_checks!(fallout);
cpp_checks!(emergency);
cpp_checks!(emergency_requirements);
cpp_checks!(turn);
cpp_checks!(message_collectors);
cpp_checks!(messages);
cpp_checks!(initialization, player_events);
cpp_checks!(game_stream);
cpp_checks!(npc_stream);
cpp_checks!(military_stream);
cpp_checks!(knowledge_stream);
cpp_checks!(civ_knowledge_stream);
cpp_checks!(targets_stream);
cpp_checks!(leader_setup);
cpp_checks!(map_generation);
cpp_checks!(start_regions);
cpp_checks!(regions);
cpp_checks!(game_components);
cpp_checks!(starting_grants);
cpp_checks!(reporting_event_units, reporting_events);
cpp_checks!(unit_state);
cpp_checks!(unit_stream);
cpp_checks!(found_city);
cpp_checks!(city_state);
cpp_checks!(builder);
cpp_checks!(builder_operations);
cpp_checks!(routes);
cpp_checks!(cleanup_orders);
cpp_checks!(wonders);
cpp_checks!(rules_cities);
cpp_checks!(production_commands);
cpp_checks!(harvest);
cpp_checks!(unit_pillage);
cpp_checks!(coastal_raid);
cpp_checks!(unit_lifetime);
cpp_checks!(dismissal_commands);
cpp_checks!(unit_owner);
cpp_checks!(purchase);
cpp_checks!(purchase_effects);
cpp_checks!(city_commands);
cpp_checks!(city_command_requests);
cpp_checks!(city_range_attack);
cpp_checks!(climate, game_climate);
cpp_checks!(random_events);
cpp_checks!(wmd_requirements);
cpp_checks!(weather);
cpp_checks!(disaster_damage);
cpp_checks!(player_effects);
cpp_checks!(player_grants);
cpp_checks!(player_bonuses);
cpp_checks!(bonus_effects);
cpp_checks!(player_requirements);
cpp_checks!(game_requirements);
cpp_checks!(relation_requirements);
cpp_checks!(treaty_requirements);
cpp_checks!(city_event_requirements);
cpp_checks!(diplomatic_requirements);
cpp_checks!(envoy_requirements);
cpp_checks!(resource_requirements);
cpp_checks!(plot_requirements);
cpp_checks!(requirement_types);
cpp_checks!(scenario_requirements);
cpp_checks!(plot_unit_requirements);

#[test]
#[ignore = "Requires checkpoint 203 and the Linux gameplay catalog"]
fn captured_plot_adjacency() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/plot_adjacency.py")
        .arg(build().join("check_plot_unit_requirements")));
}

cpp_checks!(unit_requirements);
cpp_checks!(continent_requirements);
cpp_checks!(standing_requirements);
cpp_checks!(research);
cpp_checks!(research_init);
cpp_checks!(research_catalog);
cpp_checks!(research_stream);
cpp_checks!(research_effects);
cpp_checks!(production);
cpp_checks!(production_modifiers);
cpp_checks!(production_stream);
cpp_checks!(city_stream);
cpp_checks!(player_cities_stream);
cpp_checks!(city_operation_requests);
cpp_checks!(training);
cpp_checks!(movement_nodes);
cpp_checks!(movement);
cpp_checks!(movement_effects);
cpp_checks!(placement_rules);
cpp_checks!(formation_commands);
cpp_checks!(improvement_capture);
cpp_checks!(improvement_entry);
cpp_checks!(treasury);
cpp_checks!(treasury_effects);
cpp_checks!(city_turn);
cpp_checks!(city_combat_state);
cpp_checks!(city_combat_effects);
cpp_checks!(treaty_terms);
cpp_checks!(deals);
cpp_checks!(deal_terms);
cpp_checks!(deal_messages);
cpp_checks!(diplomatic_stream);
cpp_checks!(diplomacy);

#[test]
#[ignore = "Requires checkpoint 203 and the Linux gameplay catalog"]
fn captured_diplomatic_stream() {
    run(Command::new("python3")
        .arg("tests/diplomatic_stream.py")
        .arg(build().join("check_diplomatic_stream")));
}

cpp_checks!(diplomacy_state);
cpp_checks!(player_diplomacy_stream);
cpp_checks!(diplomacy_blackboard);
cpp_checks!(diplomacy_effects);
cpp_checks!(diplomacy_actions);
cpp_checks!(diplomacy_messages);
cpp_checks!(war_declaration);
cpp_checks!(quests);
cpp_checks!(player_quests_stream);
cpp_checks!(stats, game_stats);
cpp_checks!(player_stats_stream);
cpp_checks!(rebase);
cpp_checks!(relocation_commands);
cpp_checks!(score);
cpp_checks!(great_people);
cpp_checks!(great_effects);
cpp_checks!(great_action_effects);
cpp_checks!(great_grants);
cpp_checks!(great_activation);
cpp_checks!(relics);
cpp_checks!(village);
cpp_checks!(trade);
cpp_checks!(player_trade_stream);
cpp_checks!(trade_effects);
cpp_checks!(trade_paths);
cpp_checks!(trade_requirements);
cpp_checks!(trade_operations);

#[test]
#[ignore = "Requires the pinned Linux XP2 image and offline objdump listings"]
fn allocator_assembly() {
    run(Command::new("python3").arg("tools/allocator_assembly.py"));
}

#[test]
#[ignore = "Requires the pinned Linux XP2 image, DWARF, vtables, GNU objdump listings and Clang 18"]
fn factory_assembly() {
    run(Command::new("python3").arg("tools/factory_assembly.py"));
}

#[test]
#[ignore = "Requires the original Linux host, GameCore and matching local fixture catalogs"]
fn native() {
    let dir = build();
    run(Command::new("python3")
        .arg("tests/native.py")
        .arg(dir.join("c6-decomp"))
        .arg(dir.join("runs"))
        .arg("--focused"));
}

#[test]
#[ignore = "Requires the checkpoint 203 captured save and XP2 gameplay catalog"]
fn captured_military_stream() {
    run(Command::new("python3")
        .arg("tests/military_stream.py")
        .arg(build().join("check_military_stream")));
}

#[test]
#[ignore = "Requires the Linux camp pantheon player record"]
fn captured_tree_stream() {
    run(Command::new("python3")
        .arg("tests/tree_stream.py")
        .arg(build().join("check_behavior_tree_execution")));
}

#[test]
#[ignore = "Requires the Linux international trade completion player record"]
fn captured_economic_ai_stream() {
    run(Command::new("python3")
        .arg("tests/economic_ai_stream.py")
        .arg(build().join("check_ai_cities")));
}

#[test]
#[ignore = "Requires the Linux international trade completion player record"]
fn captured_culture_ai_stream() {
    run(Command::new("python3")
        .arg("tests/culture_ai_stream.py")
        .arg(build().join("check_ai_cities")));
}

#[test]
#[ignore = "Requires the Linux international trade completion player record"]
fn captured_strategic_stream() {
    run(Command::new("python3")
        .arg("tests/strategic_stream.py")
        .arg(build().join("check_ai_cities")));
}

#[test]
#[ignore = "Requires the Linux Granary and batch 8258 core records"]
fn captured_economic_stream() {
    run(Command::new("python3")
        .arg("tests/economic_stream.py")
        .arg(build().join("check_economic_stream")));
}

#[test]
#[ignore = "Requires XP2 research batch 8258 and civic batch 28119"]
fn captured_research_stream() {
    run(Command::new("python3")
        .arg("tests/research_stream.py")
        .arg(build().join("check_research_stream")));
}

#[test]
#[ignore = "Requires XP2 batch 8258 graph streams and the matching rules catalog"]
fn captured_research_init() {
    run(Command::new("python3")
        .arg("tests/research_init.py")
        .arg(build().join("check_research_init")));
}

#[test]
#[ignore = "Requires the pinned original damage captures"]
fn captured_damage() {
    run(Command::new("python3")
        .arg("tests/damage.py")
        .arg(build().join("c6-decomp")));
}

#[test]
#[ignore = "Requires the pinned original turn captures"]
fn captured_turn() {
    run(Command::new("python3")
        .arg("tests/turn.py")
        .arg(build().join("check_turn")));
}

#[test]
#[ignore = "Requires the pinned original movement cost capture"]
fn captured_movement() {
    run(Command::new("python3")
        .arg("tests/movement.py")
        .arg(build().join("check_movement")));
}

#[test]
#[ignore = "Requires the pinned Linux XP2 trade rules catalog"]
fn captured_capabilities() {
    run(Command::new("python3")
        .arg("tests/capabilities.py")
        .arg(build().join("check_capabilities")));
}

#[test]
#[ignore = "Requires archived Linux XP2 NPC manager streams and traces"]
fn captured_npc_stream() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/npc_stream.py")
        .arg("--check")
        .arg(build().join("check_npc_stream")));
}

#[test]
#[ignore = "Requires archived Linux XP2 game streams, traces and gameplay catalog"]
fn captured_game_economy_graphs() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/game_economy_graphs.py")
        .arg(build().join("check_game_stream")));
}

#[test]
#[ignore = "Requires archived Linux XP2 knowledge streams and traces"]
fn captured_knowledge_stream() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/knowledge_stream.py")
        .arg(build().join("check_knowledge_stream")));
}

#[test]
#[ignore = "Requires archived Linux XP2 knowledge streams and traces"]
fn captured_civ_knowledge_stream() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/civ_knowledge_stream.py")
        .arg(build().join("check_civ_knowledge_stream")));
}

#[test]
#[ignore = "Requires archived Linux XP2 Targets streams and traces"]
fn captured_targets_stream() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/civ_knowledge_stream.py")
        .arg(build().join("check_targets_stream"))
        .arg("--targets"));
}

#[test]
#[ignore = "Requires archived Linux XP2 unit streams"]
fn captured_unit_stream() {
    run(Command::new("python3")
        .arg("tests/unit_stream.py")
        .arg(build().join("check_unit_stream")));
}

#[test]
#[ignore = "Requires the pinned Linux XP2 second-city capture"]
fn captured_city_names() {
    run(Command::new("python3")
        .arg("tests/game_name_manager.py")
        .arg(build().join("check_game_name_manager")));
}

#[test]
#[ignore = "Requires archived Linux XP2 GameEffects streams"]
fn captured_modifier_stream() {
    run(Command::new("python3")
        .arg("-B")
        .arg("tests/modifier_stream.py")
        .arg(build().join("check_game_effects_instance")));
}
