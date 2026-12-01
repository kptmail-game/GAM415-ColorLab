# ColorLab415 — GAM 415 Final Project Part A

## Final gallery (Week 6)

Open `ColorLab415.uproject` with Unreal Engine 5.8. The default editor and game map is `/Game/Week6/L_FinalGallery`. This preserves the Week 5 relay rooms and grounded sculpting courtyard, and adds a paint-impact range and animated landmarks visible through both portals. Turn around at the starting location to shoot the three paint panels. Walk into the blue gate to reach the orange room, then use the courtyard doorway for terrain sculpting.

Every shot uses the existing C++ projectile mesh and an independent dynamic material. Physical impacts create a randomly selected splat decal and a Niagara paint burst with the same stored color. The terrain exposes XSize/YSize and Perlin settings in the editor. The player's aiming ray selects the target; the traveling rifle projectile must collide before its impact changes nearby vertex Z values and refreshes mesh normals and collision.

### Portal feedback and verification

`Source/ColorLab415/PortalGate.cpp` contains the scene-capture implementation: the constructor creates `DestinationCapture`; `BeginPlay` creates a unique render target and binds `PortalView`; `Tick` maps camera position and rotation into the linked exit, matches projection, sets the destination clip plane, and calls `CaptureScene`. Press T to switch 1024/2048 resolution. This implementation already existed in the Week 5 submission. Week 6 adds a rotating, bobbing world-space beacon to make the live feed apparent even when the viewer stands still. It does not replace the capture with an animated texture.

The opt-in `-game -PortalSmokeTest` exports two render-target images from a stationary camera, then moves the player sideways by 120 units and checks the corresponding destination-camera translation. Inspect the rendered images as well as the log; a valid texture pointer does not prove a live feed. The same test verifies both overlap teleports, exit-facing rotation, no bounce, resolution changes, real rifle digging/raising, and terrain reset. The portal is a viewpoint transformation, not a mirror. Projectile teleportation is not implemented; only player teleportation is required by the assignment.

Final gallery additions can be built using `Tools/build_week6_final.py` after the Week 5 assets exist. The saved map is included in the repository, so running generation scripts is not needed to open the project.

## Relay Station portal level

Open `ColorLab415.uproject` in Unreal Engine 5.8. The default map is `/Game/Week5/L_RelayStation`. Press Play to start in the blue relay room. Walk into the blue gate to reach the orange room; the exit turns the player toward that room. Turn around and walk through the orange gate to return. Walk through the marked doorway on the orange room's east side to enter the separate sculpting courtyard.

WASD moves, mouse aims, Space jumps, left click fires digging rounds, right click fires raising rounds, R resets terrain, and T switches both portal targets between 1024 and 2048 pixels square. The courtyard soil has a fixed perimeter that meets the surrounding walkway, with retaining sides below ground and no solid floor intersecting the deformable surface. Its 28 x 28 grid contains 841 vertices and 1,568 triangles. Earlier maps and features remain available.

`PortalGate` owns a display mesh, overlap box, scene capture, independent render target, and dynamic material. Each frame, source-local camera position and rotation are rotated 180 degrees and transformed into the linked portal's space. This preserves distance and perspective across differently oriented gates. The capture uses the player's field of view and viewport aspect; the unlit material samples the render target with viewport UVs. Global clip planes remove geometry behind the destination. Portal displays are excluded from captures to prevent recursive feedback.

On player overlap, the linked exit location and forward direction determine the destination and controller rotation. A short cooldown on both gates and an offset outside the exit volume prevent immediate return overlaps. The level uses normal ground-based character movement and a separate courtyard for the previous projectile-driven terrain exercise.

Validation on November 23, 2026: Development Editor build passed; opt-in `-game -PortalSmokeTest` verified reciprocal links, independent targets, outbound and return overlap teleportation, exit-facing rotation, no bounce, and 2048 x 2048 targets. It fired real muzzle-spawned dig and raise projectiles into the courtyard terrain and verified both edits and reset. Rendered near/far views confirmed destination visibility and perspective. Unreal manages scene-capture passes, texture resources, and materials through its rendering APIs; the project does not issue direct graphics-driver calls.

Asset generation order: `Tools/build_week5_assets.py` creates the base level; `Tools/finish_week5_lighting.py` applies textured gray panels and dynamic lights; `Tools/build_sculpting_courtyard.py` builds the final courtyard and soil material. Generated build files, test screenshots, and recordings are excluded from version control.

## Week 4 procedural terrain revision

Open `/Game/Week4/L_TerrainLab` to revisit the terrain assignment. Press Play for the first-person rifle character. WASD moves, mouse aims, left click fires a digging round, right click fires a raising round, R resets, and F toggles repeat firing. Space jumps.

The November 17 revision addresses instructor feedback: a visible rifle spawns the existing ColorProjectile actor from its muzzle. The camera visibility ray only selects the aim point. Terrain deformation occurs exclusively in ColorProjectile::OnHit after physical projectile collision, using Hit.ImpactPoint. Missed rounds do not edit terrain. Reset destroys in-flight owned rounds before rebuilding the original surface. Earlier projectile color, decal, and Niagara effects remain intact.

ProceduralTerrain exposes XSize and YSize cell counts, spacing, Perlin height/frequency/offset, and brush radius/depth. An indexed grid shares vertices; deformation preserves indices and UVs, changes local vertex heights with radial falloff, recalculates normals/tangents, and updates the procedural mesh and collision. Grid dimensions are bounded to 1–128. Collision updates are synchronous; this is a small editor demonstration, not a packaged performance benchmark.

The blue tutorial plane contains four vertices and two triangles. The blue cube copies LOD 0 / section 0 of a CPU-readable engine cube. Tools/build_week4_assets.py creates the materials, generated level, and firing platform. The rifle uses original arrangements of engine basic meshes.

Validation: the Development Editor build succeeded. Play in Editor confirmed a muzzle-spawned round followed approximately 1.2 seconds later by PROJECTILE_TERRAIN_IMPACT and TERRAIN_EDIT; the first impact modified 64 vertices. The 64 x 48 terrain contains 3,185 vertices and 6,144 triangles. The student's revised recording shows the editor, terrain properties, rifle projectile firing, and terrain deformation. The optional nongraded slicing exercise is not implemented.

## Previous particle lab

Unreal Engine 5.8 C++ project demonstrating color-matched Niagara paint bursts, projectile materials and impact decals, plus floating dust that changes color on player overlap. Week 2 cube and decal exercises remain available.

## Open and play

Install Unreal Engine 5.8 and its supported Visual Studio C++ toolchain. Clone with Git LFS installed, run `git lfs pull`, and open `ColorLab415.uproject`. Allow Unreal to build the editor module. Open `/Game/Week3/L_ParticleLab` to revisit the particle lab.

WASD moves, mouse aims, left click fires, Space jumps, and F toggles a repeatable firing demonstration. Walk through either side cube to randomize its color and opacity independently.

Walk into the floating dust on the left side of the range to recolor it. Leave and reenter to choose another color. Each impact creates a short-lived paint burst whose material receives the same stored color as its projectile and decal.

## Implementation

- `ColorProjectile` stores one random color, gives the projectile its own dynamic material, and copies that exact value into the impact decal. Each hit randomly selects one of four original mask textures.
- `CubeDMIClass` creates a separate dynamic material per cube. Player overlaps change its Color and Opacity parameters.
- `ColorLabGameMode` supplies the first-person character, controls, demonstration firing, and HUD.
- `Content/Week2` includes the test map, three materials, and four textures. `AssetSources` contains original mask PNGs.
- `DustParticleZone` owns a trigger and Niagara component. Only player overlaps randomize its dynamic material's `ParticleColor` vector.
- `ParticleAssetTools` configures editor-only Niagara assets, the `User.ParticleMaterial` binding, paint sprite size, and compilation. Each runtime component receives its own material instance so independent shots cannot overwrite one another.
- `Tools/build_week3_assets.py` builds the particle materials, systems, and test map. The materials use the original splat mask and particle alpha, with color supplied by a dynamic material parameter. This uses a user material binding rather than a separate Niagara user color variable.
- The paint simulation adapts Epic's built-in Niagara `DirectionalBurst` system; dust adapts its `HangingParticulates` emitter. Paint uses enlarged unaligned sprites, and other template renderers are disabled. These engine templates are the simulation starting points, not original simulations.

Unreal's material and component APIs manage rendering resources through the engine's rendering abstraction; this project does not issue raw Direct3D commands. The Windows target uses DirectX 12.

## Validation

The Development Editor target compiled successfully in Unreal Engine 5.8. Runtime impact checks reported `MATCH=1` for copied color values, with all four mask indices observed. Both cube instances reported randomized color and opacity on player overlap. The submission video includes actual rendered gameplay and a source walkthrough.

Week 3 validation on November 9, 2026: the Development Editor build and asset generation completed successfully. All captured paint bursts reported `MATCH=1` and active systems. Two separate dust entries produced different colors while the system stayed active. The recording shows rendered gameplay followed by a narrated source walkthrough.

Optional `-LabCapture` captures rendered demonstration frames into `Saved/CaptureWeek3`, including two dust entries. Normal play does not capture images. Generated build files, caches, and recordings are excluded from version control; Unreal assets use Git LFS.

