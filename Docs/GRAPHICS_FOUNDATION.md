# Graphics foundation (UE 5.7)

## Enabled project renderer features
- Lumen global illumination and reflections (software tracing baseline).
- Virtual Shadow Maps.
- Nanite project support.
- Mesh distance fields.
- Motion blur disabled by default; exposure quality set to a stable baseline.

## Important limits
This enables renderer features; it does **not** create custom material graphs, textures, foliage, water, sky assets, or a finished level. Those require Unreal assets and editor/runtime validation. Nanite and hardware ray tracing have platform requirements. Hardware ray tracing is intentionally not forced on.

## First validation pass
1. Open the project in Unreal Engine 5.7 and allow shader compilation to finish.
2. Confirm the active RHI and Shader Model in Project Settings > Platforms > Windows.
3. Create a test level with a Directional Light, Sky Atmosphere, Sky Light, Volumetric Clouds, and a large ground mesh.
4. Verify Lumen GI/reflections and Virtual Shadow Maps in the viewport.
5. Test Low/Medium/High scalability on the target PC; the included scalability file is a starting point, not a benchmark.
6. If the target GPU cannot maintain performance, disable Nanite per asset where appropriate and lower GI, shadows, foliage, and resolution quality.

## Current status
Configuration committed to the graphics foundation branch. No Unreal Editor build, shader compilation, packaged build, or FPS benchmark has been run in this environment.
