# Airlift, Paradrop and Jump

The [function records](functions/relocation_commands.tsv) follow the Linux XP2
handlers and their movement queries. The evidence is the pinned library's
disassembly, symbols and relocations, cross-checked against the dispatch and
call-edge inventories.

## Commands

A missing
definition rejects the command.

* Supply building technology names in
  collection order, and resolved integer improvement property `0x65eb5c0d`
  by plot.
* Dispatch explicit commands through `Manager::MakeRequest` with the command
  hash and the [shared coordinate keys](unit_operations.md). All three
  allocate `Upgrade::Location`. The distinct typed request helpers for
  Jump and Paradrop look up Priority Target (`0x940a6c81` at `0x2d8b0a5`
  and `0x2d8d975`). Airlift's
  helper uses its own hash.

## Target selection

`CanStart` with missing or invalid coordinates searches the map. A nonempty
result writes an ordered plot array at `0x7341ab55`. Empty searches leave
the result map alone. The separate inherited `GetResults` returns false.
The ordinary manager gates apply before handler preview and execution.

Airlift ignores the preview flag. The origin and an explicit target each
need a qualifying location within radius one, including the center. District
eligibility uses the first building whose prerequisite is
`TECH_ADVANCED_FLIGHT`, positive district air capacity and an intact building
in the city. An owned intact improvement with a positive property also
qualifies. Explicit targets reject foreign units and equal formation classes
on the same layer. Enumeration instead scans complete non-center districts
at least two plots away, then improvements. Each scan includes its center
and neighbors, preserving duplicates. Enumeration and Start both require
placement status 1 with flags 5 and formation friendly count below the
unsigned plot limit.

Jump and Paradrop preview stop after the ability, type where applicable,
formation and movement gates.
Paradrop also requires friendly territory or a departure airfield, and
rejects water targets. An airfield extends the range. The improvement
occupation query uses the improvement type as the plot index. Failed gates
append untranslated keys under `0x87150719` where XP2 calls AddString.
Jump validates with flags 4 during selection and 5 at Start. Paradrop uses
5 for both. The shared drop test at `0x2bee9c0` examines only the first
occupant on the unit's layer. An empty list passes even with a zero limit.

## Execution and limits

Airlift relocates the whole formation. All report the command before placement. Airlift and Paradrop
report the origin and requested coordinates and dispatch distinct game
signals. Jump sets activity `0xbc050f9a` and uses placement options 5.
The other commands use 1. All complete movement and exhaust the current
formation even if placement returns a failure. Paradrop and Jump wake the
unit. Jump also updates both healing views and calls UpdateAutomation after
the local base report. The operation manager vtable at `0x3aff870` resolves
slots `0xc8` and `0x58` to SetActivityType and UpdateAutomation.
