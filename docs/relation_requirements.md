# Diplomatic requirements

The [function records](functions/relation_requirements.tsv) cover the Linux XP2 entry points and their [direct tests](../tests/relation_requirements.cpp). The supplied Linux symbol tables identify the routines. The pinned executable provides the branch order, subscription offsets and lambda forwarding. The tests use synthetic player identities and the live diplomatic relation table.

Bind both modifier interfaces and keep the player roster, game turn and relations live. Update the span of alive majors when that roster changes. Emit contact, turn, war, peace and alliance signals after writing the corresponding state. The caller supplies these events and emergency lookup. No new engine comparison was run.

* Contact is permanent. The elapsed-turn check compares the current turn against the meeting turn plus a signed offset. Only the context player's turn can refresh that check.
* Bilateral peace requires contact. Minimum peace duration uses the last war change. Only a positive threshold subscribes to turn starts. Peace with all majors scans the context player's opponents. The at-war requirement scans the subject's opponents.
* The separate historical check stores an ordered context and subject pair when a known subject is at war with any living major. The pair survives a peace declaration and is shared across requirement instances. Preserve this table for the lifetime of the game.
* The active alliance check requires both level and current alliance status. The emergency check reads kind 1 data and accepts any member with enough points. The event filter requires the context player first and the subject second.
* The alliance-count comparison uses the absolute owner minimum and the stock argument spelling `ChecKForFewer`. Equality passes when that flag is clear.

The player war query uses the same validity, alive and relation checks as the placement implementation. The host supplies alive status without a placement map. Missing player bindings safely fail checks that assume native player pointers.
