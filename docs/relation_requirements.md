# Diplomatic requirements

The [function records](functions/relation_requirements.tsv) cover the Linux XP2 entry points and their [direct tests](../tests/GameEffects/Requirements/Relation.cpp). The supplied Linux symbol tables identify the routines. The pinned executable provides the branch order, subscription offsets and lambda forwarding. The tests use synthetic player identities and the live diplomatic relation table.

Bind both modifier interfaces and keep the player roster, game turn and relations live. Update the span of alive majors when that roster changes. Emit contact, turn, war, peace and alliance signals after writing the corresponding state. The caller supplies these events and emergency lookup. No new engine comparison was run.

* Contact is permanent. The elapsed-turn check compares the current turn against the meeting turn plus a signed offset. Only the context player's turn can refresh that check.
* Bilateral peace requires contact. Minimum peace duration uses the last war change. Only a positive threshold subscribes to turn starts. Peace with all majors scans the context player's opponents. The at-war requirement scans the subject's opponents.
* The separate historical check stores an ordered context and subject pair when a known subject is at war with any living major. The pair survives a peace declaration and is shared across requirement instances. Preserve this table for the lifetime of the game.
* The active alliance check requires both level and current alliance status. The emergency check reads kind 1 data and accepts any member with enough points. The event filter requires the context player first and the subject second.
* The alliance-count comparison uses the absolute owner minimum and the stock argument spelling `ChecKForFewer`. Equality passes when that flag is clear.

The player war query uses the same validity, alive and relation checks as the placement implementation. The host supplies alive status without a placement map. Missing player bindings safely fail checks that assume native player pointers.

## Culture bombs

Bind the same `RelationQueries` to [tile acquisition](builder.md#culture-bombs)
and `CultureBombed`. At `0x23782c0` the subject is the acquiring player.
A positive signed tile count against the context player returns `AlwaysMet`.
Missing interfaces and nonpositive counts give `NotMet`. At `0x23fedf0`
the event adapter forwards the first and last arguments. The check at
`0x2378330` refreshes the state only for that ordered pair. The counter
is already incremented when listeners run.

## Neighbors and declarations

`WarQueries` uses the same diplomatic relation table as the treaty context. Supply the live player span on the treaties, the living major span for major-only checks, city locations and the active emergency store.

* The neighborhood check tests proximity from context to subject. A city built or destroyed by either side triggers a fresh check.
* The neighboring war check scans major opponents of the subject. It skips an opponent when the first living joint partner in player order is the context player, or the opponent's emergency includes that player. War and peace signals must involve the subject.
* The declaration check recognizes `SURPRISE_WAR` and `JOINT_WAR`. Other strings leave the type unrestricted. The joint check excludes the context as opponent and tests for any joint target shared by context and subject. Other types require the subject to have started the war. Self is permanently excluded. The optional contact test reads the context player's contact with the subject.
* A matching declaration or peace event restricts the next evaluation to its opponent. A declaration involving two members of the opponent's emergency can suppress the immediate refresh. The opponent remains set until a test consumes it. The exclusion does not apply during an ordinary scan.

Tests cover the two roster orders, the first joint partner, event direction, the one-evaluation opponent filter and the distinction between suppressing a refresh and failing the check.

## Deal and turn triggers

These three leaves always return the met state when evaluated. A triggered definition skips initial evaluation and emits a pulse on each applicable event. Forward the deal context's enactment callback to `RelationQueries::deal_enacted` and player turn notifications to `started`. The enacted check requires two distinct matching participants in either order. The turn check and the shield condition refresh on the context player's turn.

At `0x23898c0`, a deal involving the subject is scanned for the peace subtype. Virtual slot `0x18` on the Linux agreement item points to `GetSubType`. Each other term originating from the subject assigns the fixed value 10. The amount and number of terms do not increase that value. Peace and a value strictly above the whole part of `AgreementValue` record promise `0xc704ab6b` for the context player against the subject at the current turn. Supply the shared promise history writer through `add_incursion`. The deal handler itself does not invalidate the shield condition.

## Treaties, demands and promises

`TreatySignals` binds eleven requirement types to player views, diplomatic
relations, the active deal manager and proposal effects. Forward the
corresponding events with players in native order. Delegation, embassy and
demand callbacks expect the subject first. Open borders, defensive pacts
and spy detection expect the context first. Denouncement only checks
the recipient. A subject's turn refreshes alliances, friendship and
denouncements of living major friends.

The open borders test accepts a directed grant, alliance or permanent
alliance. A positive grace period adds a context turn listener. The elapsed
turn count must be nonnegative and strictly below the period. Detection
updates the context player's promise about the subject before emitting
the requirement pulse. The [direct tests](functions/treaty_requirements.tsv)
use synthetic relations, active deals and a live promise record. No
engine comparison was run for these cases.
