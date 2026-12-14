# Placement and economy test scenarios

Run these scenarios in an Unreal Editor test map after compiling the Editor target.

## Grid and placement
1. Place a house at the grid origin. It should snap to the 200 cm grid.
2. Attempt to place another house at the same location. It must be rejected.
3. Place a lumber camp adjacent to the house without overlapping cells. It must succeed.
4. Rotate a 3 x 2 farm by 90 degrees. Occupancy must use a 2 x 3 footprint.
5. Attempt a placement without enough resources. It must fail without changing any resource amount.
6. Remove a building by its GUID. Its occupied cells must become available again.

## Worker allocation and production
1. Place a lumber camp and assign two workers from the current population.
2. Attempt to assign more workers than the settlement has available. The assignment must be rejected.
3. Assign workers to a house or storage building. The assignment must be rejected.
4. Advance one simulation day. Two lumber camp workers should add six wood.
5. Assign workers to a farm and quarry and verify their respective daily output.
6. Pause simulation and verify that day count and resources remain unchanged.

## Population and food
1. With enough food, each day consumes one food per resident.
2. With no farm production and insufficient food, population decreases by one per day.
3. With free housing and a sustained food surplus, population grows after three qualifying days.
4. Build a house and verify housing capacity increases by four.

## Save/load
1. Save resources, buildings, assigned workers, population and day count.
2. Change all of those values, then load the save.
3. Verify that every saved value and building transform is restored.
4. Verify that overlapping building records in a deliberately edited test save are not both accepted.

The project has not yet been compiled or run in Unreal Editor in this environment. These are acceptance scenarios, not claims of completed runtime testing.
