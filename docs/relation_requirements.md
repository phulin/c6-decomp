# Diplomatic requirements

* Contact is permanent. Only the context player's turn can refresh that check.
* Bilateral peace requires contact. Minimum peace duration uses the last war change. Only a positive threshold subscribes to turn starts. Peace with all majors scans the context player's opponents. The at-war requirement scans the subject's opponents.
* The separate historical check stores an ordered context and subject pair when a known subject is at war with any living major. The pair survives a peace declaration and is shared across requirement instances.
* The event filter requires the context player first and the subject second.
* The alliance-count comparison uses the absolute owner minimum and the stock argument spelling `ChecKForFewer`. Equality passes when that flag is clear.

## Culture bombs

At `0x23782c0` the subject is the acquiring player.
A positive signed tile count against the context player returns `AlwaysMet`.
Missing interfaces and nonpositive counts give `NotMet`. At `0x23fedf0`
the event adapter forwards the first and last arguments. The check at
`0x2378330` refreshes the state only for that ordered pair. The counter
is already incremented when listeners run.

## Neighbors and declarations

* A city built or destroyed by either side triggers a fresh check.
* The neighboring war check scans major opponents of the subject. It skips an opponent when the first living joint partner in player order is the context player, or the opponent's emergency includes that player. War and peace signals must involve the subject.
* The declaration check recognizes `SURPRISE_WAR` and `JOINT_WAR`. Other strings leave the type unrestricted. Other types require the subject to have started the war. Self is permanently excluded.
* A matching declaration or peace event restricts the next evaluation to its opponent. A declaration involving two members of the opponent's emergency can suppress the immediate refresh. The opponent remains set until a test consumes it. The exclusion does not apply during an ordinary scan.

## Deal and turn triggers

These three leaves always return the met state when evaluated. A triggered definition skips initial evaluation and emits a pulse on each applicable event. The turn check and the shield condition refresh on the context player's turn.

At `0x23898c0`, a deal involving the subject is scanned for the peace subtype. Virtual slot `0x18` on the Linux agreement item points to `GetSubType`. Each other term originating from the subject assigns the fixed value 10. The amount and number of terms do not increase that value. Peace and a value strictly above the whole part of `AgreementValue` record promise `0xc704ab6b` for the context player against the subject at the current turn. The deal handler itself does not invalidate the shield condition.

## Treaties, demands and promises

Delegation, embassy and
demand callbacks expect the subject first. Denouncement only checks
the recipient. A subject's turn refreshes alliances, friendship and
denouncements of living major friends.

The open borders test accepts a directed grant, alliance or permanent
alliance. A positive grace period adds a context turn listener. The elapsed
turn count must be nonnegative and strictly below the period. Detection
updates the context player's promise about the subject before emitting
the requirement pulse.
