# Building and save system

## Current prototype scope

The C++ foundation now contains a grid-based settlement placement system and a local save slot.

### Building catalogue

| Building | Footprint | Cost | Current purpose |
|---|---:|---|---|
| Wooden house | 2 x 2 cells | 30 wood, 5 food | Housing capacity: 4 |
| Lumber camp | 2 x 2 cells | 20 wood | Production site placeholder |
| Farm | 3 x 2 cells | 15 wood, 5 stone | Production site placeholder |
| Quarry | 2 x 3 cells | 15 wood, 5 food | Production site placeholder |
| Storage | 2 x 2 cells | 25 wood, 10 stone | Storage building placeholder |

Starting stock remains 100 wood, 50 food and 25 stone.

## Placement flow

1. Ask the world building subsystem for a snapped location.
2. Call `CanPlaceBuilding` to check the complete footprint.
3. Call `TryPlaceBuilding` to atomically check and spend the cost, spawn the actor and reserve occupied cells.
4. Subscribe to `OnBuildingPlaced` if UI or other systems need placement notifications.
5. Call `RemoveBuilding` with the actor's GUID to remove a building. Optional half-cost refund is supported.

The first visual placeholder uses Unreal's engine basic cube mesh. Replace it with project-owned meshes/materials when the art pass begins.

## Save/load

`URKSaveSubsystem` exposes:

- `SaveCurrentGame`
- `LoadCurrentGame`
- `DoesSaveExist`
- `OnSaveCompleted`
- `OnLoadCompleted`

The save contains a version number, UTC timestamp, resource stock and building type/transform/GUID records. The slot is `RUS_KINGDOM_SLOT_01`, user index 0.

## Known prototype limits

- No terrain-aware slope, water, road or biome validation yet.
- Grid origin and cell size are currently subsystem defaults (world origin and 200 cm).
- Production buildings are catalogue entries only; worker assignment and production ticks are not implemented yet.
- The prototype building mesh is a cube, not final art.
- Save/load is local single-slot storage; no cloud sync or multiple profiles.
- The C++ has not yet been compiled in Unreal Editor in this environment.

## Required editor verification

1. Generate project files with the project's Unreal Engine 5.7 installation.
2. Build the `RusKingdomEditor` target.
3. Open an empty test map and set `ARKGameMode` as its GameMode.
4. Obtain `URKBuildingSubsystem` from the world and test every building type.
5. Verify overlapping footprints are rejected and failed placements do not spend resources.
6. Remove a building and verify its cells become available again.
7. Save, change stock/buildings, load, and compare the restored state.
