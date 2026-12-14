# Settlement simulation

## Daily loop

The world simulation advances one settlement day every 120 real-time seconds by default. The duration can be adjusted on the subsystem instance. The simulation can be paused from Blueprint or C++.

Each day:
1. Assigned workers produce resources.
2. Lumber camps produce 3 wood per worker.
3. Farms produce 4 food per worker.
4. Quarries produce 2 stone per worker.
5. Each resident consumes 1 food.
6. If food is insufficient, population decreases by one.
7. If housing is available and the food stock remains at least twice the population after consumption, three consecutive surplus days add one resident.

The settlement starts with four residents and a base housing capacity of four. Each wooden house adds four capacity.

## Worker assignment

Use `URKBuildingSubsystem::AssignWorkers(BuildingId, WorkerCount, TotalPopulation)`. Only lumber camps, farms and quarries accept workers. The subsystem rejects assignments that would allocate more workers than the supplied population.

Worker assignments are stored on building actors and included in building save records.

## Events and UI hooks

- `OnDayAdvanced(Day, Population)`
- `GetDayProgress()`
- `GetPopulation()`
- `GetHousingCapacity()`
- `SetSimulationPaused(bool)`

The UI can bind to the day event and query the resource subsystem for current stock.

## Prototype assumptions

This is an intentionally small deterministic economy loop. It does not yet include seasons, illness, taxes, happiness, job wages, building upkeep, storage limits or pathfinding.
